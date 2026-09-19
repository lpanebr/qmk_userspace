// SPDX-License-Identifier: GPL-2.0-or-later
// Local RGB protocol. Layout and key processing remain in keymap.c.
#include QMK_KEYBOARD_H
#include "raw_hid.h"
#include "rgblight.h"
#include "eeconfig.h"
#include "transactions.h"
#include "atomic_util.h"
#include <string.h>

#define FRAME_SIZE 32
#define AUTOSAVE_MS 1000
#define SYNC_MS 100
#define CAPS 1
#define STATE 2
#define SET 3
#define SAVE 4

typedef struct { uint8_t id, base, count, stride; } effect_t;
static const effect_t effects[] PROGMEM = {
    {1, RGBLIGHT_MODE_STATIC_LIGHT, 1, 1},
#ifdef RGBLIGHT_EFFECT_BREATHING
    {2, RGBLIGHT_MODE_BREATHING, 4, 1},
#endif
#ifdef RGBLIGHT_EFFECT_RAINBOW_MOOD
    {3, RGBLIGHT_MODE_RAINBOW_MOOD, 3, 1},
#endif
#ifdef RGBLIGHT_EFFECT_RAINBOW_SWIRL
    {4, RGBLIGHT_MODE_RAINBOW_SWIRL, 3, 2},
    {5, RGBLIGHT_MODE_RAINBOW_SWIRL + 1, 3, 2},
#endif
#ifdef RGBLIGHT_EFFECT_STATIC_GRADIENT
    {16, RGBLIGHT_MODE_STATIC_GRADIENT, 1, 1},
    {17, RGBLIGHT_MODE_STATIC_GRADIENT + 1, 1, 1},
    {18, RGBLIGHT_MODE_STATIC_GRADIENT + 2, 1, 1},
    {19, RGBLIGHT_MODE_STATIC_GRADIENT + 3, 1, 1},
    {20, RGBLIGHT_MODE_STATIC_GRADIENT + 4, 1, 1},
    {21, RGBLIGHT_MODE_STATIC_GRADIENT + 5, 1, 1},
    {22, RGBLIGHT_MODE_STATIC_GRADIENT + 6, 1, 1},
    {23, RGBLIGHT_MODE_STATIC_GRADIENT + 7, 1, 1},
    {24, RGBLIGHT_MODE_STATIC_GRADIENT + 8, 1, 1},
    {25, RGBLIGHT_MODE_STATIC_GRADIENT + 9, 1, 1},
#endif
};

static rgblight_config_t observed;
static rgblight_config_t last_sent;
static volatile uint8_t incoming[sizeof(rgblight_config_t)];
static volatile bool incoming_ready;
static bool initialized, sync_valid, paused, peer_saved;
static rgblight_config_t persisted_cache;
static uint32_t changed_at, synced_at;

static rgblight_config_t current(void) {
    rgblight_config_t c = {.raw = rgblight_read_qword()};
    return c;
}

// Compare defined fields, not padding/reserved bits in the EEPROM union.
static bool equal(rgblight_config_t a, rgblight_config_t b) {
    return a.enable == b.enable && a.mode == b.mode && a.hue == b.hue &&
           a.sat == b.sat && a.val == b.val && a.speed == b.speed && a.velocikey == b.velocikey;
}

static bool dirty(rgblight_config_t c) {
    rgblight_config_t saved;
    eeconfig_read_rgblight(&saved);
    return !equal(c, saved);
}

static void persist(rgblight_config_t c) {
    if (dirty(c)) eeconfig_update_rgblight(&c);
    ATOMIC_BLOCK_RESTORESTATE { persisted_cache = c; }
}

static void observe(rgblight_config_t c) {
    if (!initialized || !equal(c, observed)) {
        observed = c;
        initialized = true;
        changed_at = timer_read32();
    }
}

static effect_t effect_at(uint8_t i) {
    effect_t e;
    memcpy_P(&e, &effects[i], sizeof(e));
    return e;
}

static bool effect_by_id(uint8_t id, effect_t *out) {
    for (uint8_t i = 0; i < sizeof(effects) / sizeof(effects[0]); ++i) {
        effect_t e = effect_at(i);
        if (e.id == id) { *out = e; return true; }
    }
    return false;
}

static void decode_mode(uint8_t mode, uint8_t *id, uint8_t *speed) {
    *id = 0; *speed = 0;
    for (uint8_t i = 0; i < sizeof(effects) / sizeof(effects[0]); ++i) {
        effect_t e = effect_at(i);
        for (uint8_t s = 0; s < e.count; ++s) {
            if (mode == e.base + s * e.stride) { *id = e.id; *speed = s; return; }
        }
    }
}

static void state_payload(uint8_t *p) {
    rgblight_config_t c = current();
    p[0] = c.enable; p[1] = c.hue; p[2] = c.sat; p[3] = c.val;
    decode_mode(c.mode, &p[4], &p[5]);
    p[6] = dirty(c) || !sync_valid || !peer_saved || !equal(c, last_sent);
}

static bool zeros(const uint8_t *p, uint8_t n) {
    while (n--) if (*p++) return false;
    return true;
}

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (length != FRAME_SIZE || memcmp(data, "DRGB", 4)) return;
    uint8_t reply[FRAME_SIZE] = {'D', 'R', 'G', 'B', 1, data[5], data[6], 0};
    uint8_t *p = reply + 8;
    const uint8_t *q = data + 8;
    if (data[4] != 1) reply[7] = 1;
    else if (data[7]) reply[7] = 3;
    else if (data[6] < CAPS || data[6] > SAVE) reply[7] = 2;
    else if ((data[6] != SET && !zeros(q, 24)) ||
             (data[6] == SET && (!q[0] || (q[0] & 0xc0) || !zeros(q + 7, 17)))) reply[7] = 3;
    else if (paused || !is_keyboard_master()) reply[7] = 5;
    else if (data[6] == CAPS) {
        p[0] = 1; p[1] = 255; p[2] = 255; p[3] = RGBLIGHT_LIMIT_VAL;
        p[4] = AUTOSAVE_MS & 255; p[5] = AUTOSAVE_MS >> 8;
        for (uint8_t i = 0; i < sizeof(effects) / sizeof(effects[0]); ++i) {
            effect_t e = effect_at(i);
            p[6 + e.id / 8] |= 1 << (e.id % 8);
            if (e.count > 1) p[10 + e.id / 8] |= 1 << (e.id % 8);
        }
        p[14] = 3; p[15] = 2;
    } else if (data[6] == SET) {
        rgblight_config_t c = current();
        for (uint8_t i = 0; i < 6; ++i) if (!(q[0] & (1 << i)) && q[i + 1]) reply[7] = 3;
        if ((q[0] & 1) && q[1] > 1) reply[7] = 4;
        if ((q[0] & 8) && q[4] > RGBLIGHT_LIMIT_VAL) reply[7] = 4;
        uint8_t id, speed;
        decode_mode(c.mode, &id, &speed);
        if (q[0] & 16) { id = q[5]; speed = 0; }
        if (q[0] & 32) speed = q[6];
        effect_t e;
        if (!effect_by_id(id, &e) || speed >= e.count) reply[7] = 4;
        if (!reply[7]) {
            if (q[0] & 1) c.enable = q[1];
            if (q[0] & 2) c.hue = q[2];
            if (q[0] & 4) c.sat = q[3];
            if (q[0] & 8) c.val = q[4];
            if (q[0] & 48) c.mode = e.base + speed * e.stride;
            if (!equal(c, current())) rgblight_update_qword(c.raw);
            observe(current());
            state_payload(p);
        }
    } else {
        if (data[6] == SAVE) persist(current());
        state_payload(p);
    }
    raw_hid_send(reply, FRAME_SIZE);
}

// RPC only transfers bounded RGB config between matching firmware builds.
// EEPROM writes and LED work run later, outside the transport callback.
static void receive_rgb(uint8_t in_len, const void *in, uint8_t out_len, void *out) {
    if (in_len != sizeof(rgblight_config_t) || out_len != 1) return;
    rgblight_config_t requested;
    memcpy(&requested, in, sizeof(requested));
    *(uint8_t *)out = equal(requested, persisted_cache);
    const uint8_t *bytes = in;
    for (uint8_t i = 0; i < sizeof(incoming); ++i) incoming[i] = bytes[i];
    incoming_ready = true;
}

void keyboard_post_init_user(void) {
    eeconfig_read_rgblight(&persisted_cache);
    transaction_register_rpc(DRACULAD_RGB_SYNC, receive_rgb);
}

void suspend_power_down_user(void) { paused = true; }
void suspend_wakeup_init_user(void) { paused = false; sync_valid = false; }

void housekeeping_task_user(void) {
    if (paused) return;
    if (is_keyboard_master()) {
        rgblight_config_t c = current();
        observe(c);
        // Retry failed transfers, refresh every second, never block every scan.
        if (timer_elapsed32(synced_at) >= SYNC_MS &&
            (!sync_valid || !peer_saved || !equal(c, last_sent) || timer_elapsed32(synced_at) >= 1000)) {
            synced_at = timer_read32();
            uint8_t saved = 0;
            sync_valid = transaction_rpc_exec(DRACULAD_RGB_SYNC, sizeof(c), &c, 1, &saved);
            peer_saved = sync_valid && saved == 1;
            if (sync_valid) last_sent = c;
        }
    } else {
        rgblight_config_t c;
        bool ready = false;
        ATOMIC_BLOCK_RESTORESTATE {
            if (incoming_ready) {
                uint8_t *bytes = (uint8_t *)&c;
                for (uint8_t i = 0; i < sizeof(c); ++i) bytes[i] = incoming[i];
                incoming_ready = false;
                ready = true;
            }
        }
        if (ready) {
            if (!equal(c, current())) rgblight_update_qword(c.raw);
            observe(c);
        }
    }
    // Secondary saves only the last primary snapshot, never its sleep state.
    if (initialized && timer_elapsed32(changed_at) >= AUTOSAVE_MS) persist(observed);
}
