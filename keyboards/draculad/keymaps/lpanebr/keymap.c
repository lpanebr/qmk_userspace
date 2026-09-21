/*
Copyright 2021 @mangoiv

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H
#include "keymap_brazilian_abnt2.h"


enum custom_keycodes {
  ACUT_A = SAFE_RANGE,
  ACUT_E,
  ACUT_I,
  ACUT_O,
  ACUT_U,
  EMAIL,
  MY_GRV,
  MY_ACUT,
};

enum layer_number {
  _BASE,
  _NUM,
  _MUS,
  _NAV,
  _EXTRA,
  _FUNC,
  _FUNC2,
  _EDIT,
  _SNIPS
};

// Tap Dance declarations
enum {
  TD_Q_ESC,
  TD_C_CEDIL,
  TD_QTS,
  TD_SPC_LAYERS,
};

typedef enum {
  SPC_LAYERS_NONE,
  SPC_LAYERS_SINGLE_TAP,
  SPC_LAYERS_SINGLE_HOLD,
  SPC_LAYERS_DOUBLE_HOLD,
  SPC_LAYERS_TRIPLE_HOLD,
} spc_layers_state_t;

static spc_layers_state_t spc_layers_state = SPC_LAYERS_NONE;

void spc_layers_finished(tap_dance_state_t *state, void *user_data) {
  if (state->count == 1) {
    spc_layers_state = state->pressed && !state->interrupted ? SPC_LAYERS_SINGLE_HOLD : SPC_LAYERS_SINGLE_TAP;
  } else if (state->count == 2 && state->pressed) {
    spc_layers_state = SPC_LAYERS_DOUBLE_HOLD;
  } else if (state->count == 3 && state->pressed) {
    spc_layers_state = SPC_LAYERS_TRIPLE_HOLD;
  }

  switch (spc_layers_state) {
    case SPC_LAYERS_SINGLE_TAP:
      tap_code(KC_SPC);
      break;
    case SPC_LAYERS_SINGLE_HOLD:
      layer_on(_NUM);
      break;
    case SPC_LAYERS_DOUBLE_HOLD:
      layer_on(_FUNC);
      break;
    case SPC_LAYERS_TRIPLE_HOLD:
      layer_on(_FUNC2);
      break;
    default:
      break;
  }
}

void spc_layers_reset(tap_dance_state_t *state, void *user_data) {
  switch (spc_layers_state) {
    case SPC_LAYERS_SINGLE_HOLD:
      layer_off(_NUM);
      break;
    case SPC_LAYERS_DOUBLE_HOLD:
      layer_off(_FUNC);
      break;
    case SPC_LAYERS_TRIPLE_HOLD:
      layer_off(_FUNC2);
      break;
    default:
      break;
  }

  spc_layers_state = SPC_LAYERS_NONE;
}

// Tap Dance definitions
tap_dance_action_t tap_dance_actions[] = {
  [TD_Q_ESC] = ACTION_TAP_DANCE_DOUBLE(KC_Q, KC_ESC),
  [TD_C_CEDIL] = ACTION_TAP_DANCE_DOUBLE(KC_C, BR_CCED),
  [TD_QTS] = ACTION_TAP_DANCE_DOUBLE(BR_QUOT, BR_DQUO),
  [TD_SPC_LAYERS] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, spc_layers_finished, spc_layers_reset),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
//    ┌───┬───────────┬───────────┬───────────────┬──────────┐   ┌─────────────┬───────────────┬───────────┬───────────┬────────────────┐
//    │ q │     w     │     e     │       r       │    t     │   │      y      │       u       │ LT(0, i)  │     o     │       p        │
//    ├───┼───────────┼───────────┼───────────────┼──────────┤   ├─────────────┼───────────────┼───────────┼───────────┼────────────────┤
//    │ a │ LALT_T(s) │ LCTL_T(d) │   LSFT_T(f)   │    g     │   │      h      │   RSFT_T(j)   │ RCTL_T(k) │ RALT_T(l) │    BR_TILD     │
//    ├───┼───────────┼───────────┼───────────────┼──────────┤   ├─────────────┼───────────────┼───────────┼───────────┼────────────────┤
//    │ z │     x     │     c     │       v       │    b     │   │      n      │       m       │     ,     │     .     │ LT(0, BR_SLSH) │
//    └───┴───────────┴───────────┴───────────────┼──────────┤   ├─────────────┼───────────────┴───────────┴───────────┴────────────────┘
//                                                │    no    │   │     no      │
//                    ┌───────────┬───────────────┼──────────┤   ├─────────────┼───────────────┬───────────┐
//                    │   lgui    │ LT(_NAV, spc) │ MO(_MUS) │   │ RGUI_T(ent) │ TD(SPC layers) │ csag-none │
//                    └───────────┴───────────────┴──────────┘   └─────────────┴───────────────┴───────────┘
[_BASE] = LAYOUT(
  KC_Q , KC_W         , KC_E         , KC_R             , KC_T     ,     KC_Y           , KC_U             , LT(0, KC_I)  , KC_O         , KC_P          ,
  KC_A , LALT_T(KC_S) , LCTL_T(KC_D) , LSFT_T(KC_F)     , KC_G     ,     KC_H           , RSFT_T(KC_J)     , RCTL_T(KC_K) , RALT_T(KC_L) , BR_TILD       ,
  KC_Z , KC_X         , KC_C         , KC_V             , KC_B     ,     KC_N           , KC_M             , KC_COMM      , KC_DOT       , LT(0, BR_SLSH),
                                                          XXXXXXX  ,     XXXXXXX                                                                         ,
                        KC_LGUI      , LT(_NAV, KC_SPC) , MO(_MUS) ,     RGUI_T(KC_ENT) , TD(TD_SPC_LAYERS) , KC_HYPR
),

//    ┌─────────┬──────────────┬──────────────┬──────────────┬──────┐   ┌─────────┬───────────┬───────────┬───────────┬──────┐
//    │   esc   │      no      │              │      no      │  no  │   │ BR_GRV  │     7     │     8     │     9     │  -   │
//    ├─────────┼──────────────┼──────────────┼──────────────┼──────┤   ├─────────┼───────────┼───────────┼───────────┼──────┤
//    │  caps   │ LALT_T(kp_*) │ LCTL_T(kp_-) │ LSFT_T(kp_+) │ kp_= │   │ BR_ACUT │ RSFT_T(4) │ RCTL_T(5) │ RALT_T(6) │ bspc │
//    ├─────────┼──────────────┼──────────────┼──────────────┼──────┤   ├─────────┼───────────┼───────────┼───────────┼──────┤
//    │ BR_BSLS │      no      │   BR_CCED    │      no      │  no  │   │    0    │     1     │     2     │     3     │ del  │
//    └─────────┴──────────────┴──────────────┴──────────────┼──────┤   ├─────────┼───────────┴───────────┴───────────┴──────┘
//                                                           │  no  │   │   no    │
//                             ┌──────────────┬──────────────┼──────┤   ├─────────┼───────────┬───────────┐
//                             │              │  MO(_EDIT)   │ ent  │   │         │           │           │
//                             └──────────────┴──────────────┴──────┘   └─────────┴───────────┴───────────┘
[_NUM] = LAYOUT(
  KC_ESC  , XXXXXXX         , _______         , XXXXXXX         , XXXXXXX ,     BR_GRV  , KC_7         , KC_8         , KC_9         , KC_MINS,
  KC_CAPS , LALT_T(KC_PAST) , LCTL_T(KC_PMNS) , LSFT_T(KC_PPLS) , KC_PEQL ,     BR_ACUT , RSFT_T(KC_4) , RCTL_T(KC_5) , RALT_T(KC_6) , KC_BSPC,
  BR_BSLS , XXXXXXX         , BR_CCED         , XXXXXXX         , XXXXXXX ,     KC_0    , KC_1         , KC_2         , KC_3         , KC_DEL ,
                                                                  XXXXXXX ,     XXXXXXX                                                       ,
                              _______         , MO(_EDIT)       , KC_ENT  ,     _______ , _______      , _______
),

//    ┌─────────────────┬────────────┬─────────┬─────────┬────────────┐   ┌─────────┬───────────┬─────────┬────────┬──────┐
//    │       esc       │ C(S(pgup)) │ C(pgup) │ C(pgdn) │ C(S(pgdn)) │   │ BR_CIRC │  BR_QUOT  │ BR_DQUO │ BR_DLR │      │
//    ├─────────────────┼────────────┼─────────┼─────────┼────────────┤   ├─────────┼───────────┼─────────┼────────┼──────┤
//    │ LT(_EXTRA, esc) │    lalt    │  lctl   │  lsft   │    tab     │   │  left   │   down    │   up    │  rght  │ bspc │
//    ├─────────────────┼────────────┼─────────┼─────────┼────────────┤   ├─────────┼───────────┼─────────┼────────┼──────┤
//    │ LT(_EXTRA, esc) │  MS_WHLL   │ MS_WHLU │ MS_WHLD │  MS_WHLR   │   │  home   │   pgdn    │  pgup   │  end   │ del  │
//    └─────────────────┴────────────┴─────────┴─────────┼────────────┤   ├─────────┼───────────┴─────────┴────────┴──────┘
//                                                       │     no     │   │   no    │
//                                   ┌─────────┬─────────┼────────────┤   ├─────────┼───────────┬─────────┐
//                                   │         │         │            │   │         │ MO(_EDIT) │         │
//                                   └─────────┴─────────┴────────────┘   └─────────┴───────────┴─────────┘
[_NAV] = LAYOUT(
  KC_ESC             , C(S(KC_PGUP)) , C(KC_PGUP) , C(KC_PGDN) , C(S(KC_PGDN)) ,     BR_CIRC , BR_QUOT   , BR_DQUO , BR_DLR  , _______,
  LT(_EXTRA, KC_ESC) , KC_LALT       , KC_LCTL    , KC_LSFT    , KC_TAB        ,     KC_LEFT , KC_DOWN   , KC_UP   , KC_RGHT , KC_BSPC,
  LT(_EXTRA, KC_ESC) , MS_WHLL       , MS_WHLU    , MS_WHLD    , MS_WHLR       ,     KC_HOME , KC_PGDN   , KC_PGUP , KC_END  , KC_DEL ,
                                                                 XXXXXXX       ,     XXXXXXX                                          ,
                                       _______    , _______    , _______       ,     _______ , MO(_EDIT) , _______
),

//    ┌─────────┬──────────────┬──────────────┬──────────────┬─────────┐   ┌─────────┬───────────┬────────────┬───────────┬──────┐
//    │   esc   │   BR_LCBR    │   BR_LBRC    │   BR_LPRN    │ BR_EXLM │   │ BR_GRV  │     7     │     8      │     9     │      │
//    ├─────────┼──────────────┼──────────────┼──────────────┼─────────┤   ├─────────┼───────────┼────────────┼───────────┼──────┤
//    │  kp_/   │ LALT_T(kp_*) │ LCTL_T(kp_-) │ LSFT_T(kp_+) │  kp_=   │   │ BR_ACUT │ RSFT_T(4) │ RCTL_T(5)  │ RALT_T(6) │ bspc │
//    ├─────────┼──────────────┼──────────────┼──────────────┼─────────┤   ├─────────┼───────────┼────────────┼───────────┼──────┤
//    │ BR_BSLS │   BR_RCBR    │   BR_RBRC    │   BR_RPRN    │ BR_AMPR │   │    0    │     1     │     2      │     3     │ del  │
//    └─────────┴──────────────┴──────────────┴──────────────┼─────────┤   ├─────────┼───────────┴────────────┴───────────┴──────┘
//                                                           │   no    │   │   no    │
//                             ┌──────────────┬──────────────┼─────────┤   ├─────────┼───────────┬────────────┐
//                             │              │  MO(_EDIT)   │   ent   │   │         │ MO(_FUNC) │ MO(_FUNC2) │
//                             └──────────────┴──────────────┴─────────┘   └─────────┴───────────┴────────────┘
[_EXTRA] = LAYOUT(
  KC_ESC  , BR_LCBR         , BR_LBRC         , BR_LPRN         , BR_EXLM ,     BR_GRV  , KC_7         , KC_8         , KC_9         , _______,
  KC_PSLS , LALT_T(KC_PAST) , LCTL_T(KC_PMNS) , LSFT_T(KC_PPLS) , KC_PEQL ,     BR_ACUT , RSFT_T(KC_4) , RCTL_T(KC_5) , RALT_T(KC_6) , KC_BSPC,
  BR_BSLS , BR_RCBR         , BR_RBRC         , BR_RPRN         , BR_AMPR ,     KC_0    , KC_1         , KC_2         , KC_3         , KC_DEL ,
                                                                  XXXXXXX ,     XXXXXXX                                                       ,
                              _______         , MO(_EDIT)       , KC_ENT  ,     _______ , MO(_FUNC)    , MO(_FUNC2)
),

//    ┌─────┬─────┬──────┬──────┬──────┐   ┌─────┬─────┬─────┬────┬─────────┐
//    │ esc │     │ bRID │ bRIU │ pscr │   │ f12 │ f7  │ f8  │ f9 │ QK_BOOT │
//    ├─────┼─────┼──────┼──────┼──────┤   ├─────┼─────┼─────┼────┼─────────┤
//    │     │     │ vold │ volu │ mute │   │ f11 │ f4  │ f5  │ f6 │  bspc   │
//    ├─────┼─────┼──────┼──────┼──────┤   ├─────┼─────┼─────┼────┼─────────┤
//    │     │     │ mprv │ mnxt │ mply │   │ f10 │ f1  │ f2  │ f3 │   del   │
//    └─────┴─────┴──────┴──────┼──────┤   ├─────┼─────┴─────┴────┴─────────┘
//                              │  no  │   │ no  │
//                ┌──────┬──────┼──────┤   ├─────┼─────┬─────┐
//                │      │      │ ent  │   │     │     │     │
//                └──────┴──────┴──────┘   └─────┴─────┴─────┘
[_FUNC] = LAYOUT(
  KC_ESC  , _______ , KC_BRID , KC_BRIU , KC_PSCR ,     KC_F12  , KC_F7   , KC_F8   , KC_F9 , QK_BOOT,
  _______ , _______ , KC_VOLD , KC_VOLU , KC_MUTE ,     KC_F11  , KC_F4   , KC_F5   , KC_F6 , KC_BSPC,
  _______ , _______ , KC_MPRV , KC_MNXT , KC_MPLY ,     KC_F10  , KC_F1   , KC_F2   , KC_F3 , KC_DEL ,
                                          XXXXXXX ,     XXXXXXX                                      ,
                      _______ , _______ , KC_ENT  ,     _______ , _______ , _______
),

//    ┌─────┬─────┬─────────┬─────────┬──────┐   ┌─────┬─────┬─────┬─────┬─────────┐
//    │ esc │     │ UG_SPDD │ UG_SPDU │ comp │   │ f24 │ f19 │ f20 │ f21 │ QK_BOOT │
//    ├─────┼─────┼─────────┼─────────┼──────┤   ├─────┼─────┼─────┼─────┼─────────┤
//    │     │     │ UG_HUED │ UG_HUEU │ calc │   │ f23 │ f16 │ f17 │ f18 │  bspc   │
//    ├─────┼─────┼─────────┼─────────┼──────┤   ├─────┼─────┼─────┼─────┼─────────┤
//    │     │     │ UG_PREV │ UG_NEXT │ mjct │   │ f22 │ f13 │ f14 │ f15 │   del   │
//    └─────┴─────┴─────────┴─────────┼──────┤   ├─────┼─────┴─────┴─────┴─────────┘
//                                    │  no  │   │ no  │
//                ┌─────────┬─────────┼──────┤   ├─────┼─────┬─────┐
//                │         │         │ ent  │   │     │     │     │
//                └─────────┴─────────┴──────┘   └─────┴─────┴─────┘
[_FUNC2] = LAYOUT(
  KC_ESC  , _______ , UG_SPDD , UG_SPDU , KC_MYCM ,     KC_F24  , KC_F19  , KC_F20  , KC_F21 , QK_BOOT,
  _______ , _______ , UG_HUED , UG_HUEU , KC_CALC ,     KC_F23  , KC_F16  , KC_F17  , KC_F18 , KC_BSPC,
  _______ , _______ , UG_PREV , UG_NEXT , KC_EJCT ,     KC_F22  , KC_F13  , KC_F14  , KC_F15 , KC_DEL ,
                                          XXXXXXX ,     XXXXXXX                                       ,
                      _______ , _______ , KC_ENT  ,     _______ , _______ , _______
),

//    ┌──────┬──────────┬─────────────────┬───────────┬─────────────┐   ┌─────────┬─────────┬─────────┬─────────┬──────┐
//    │ esc  │ MS_LEFT  │     MS_ACL1     │  MS_ACL0  │   MS_RGHT   │   │ MS_WHLL │ MS_WHLD │ MS_WHLU │ MS_WHLR │      │
//    ├──────┼──────────┼─────────────────┼───────────┼─────────────┤   ├─────────┼─────────┼─────────┼─────────┼──────┤
//    │ lalt │ MS_BTN2  │     MS_BTN3     │  MS_BTN1  │     tab     │   │ MS_LEFT │ MS_DOWN │  MS_UP  │ MS_RGHT │ bspc │
//    ├──────┼──────────┼─────────────────┼───────────┼─────────────┤   ├─────────┼─────────┼─────────┼─────────┼──────┤
//    │ lsft │ www_back │ LCTL(LSFT(tab)) │ LCTL(tab) │ www_forward │   │ MS_WHLL │ MS_WHLD │ MS_WHLU │ MS_WHLR │ del  │
//    └──────┴──────────┴─────────────────┴───────────┼─────────────┤   ├─────────┼─────────┴─────────┴─────────┴──────┘
//                                                    │     no      │   │   no    │
//                      ┌─────────────────┬───────────┼─────────────┤   ├─────────┼─────────┬─────────┐
//                      │                 │           │             │   │   ent   │         │         │
//                      └─────────────────┴───────────┴─────────────┘   └─────────┴─────────┴─────────┘
[_MUS] = LAYOUT(
  KC_ESC  , MS_LEFT , MS_ACL1            , MS_ACL0      , MS_RGHT ,     MS_WHLL , MS_WHLD , MS_WHLU , MS_WHLR , _______,
  KC_LALT , MS_BTN2 , MS_BTN3            , MS_BTN1      , KC_TAB  ,     MS_LEFT , MS_DOWN , MS_UP   , MS_RGHT , KC_BSPC,
  KC_LSFT , KC_WBAK , LCTL(LSFT(KC_TAB)) , LCTL(KC_TAB) , KC_WFWD ,     MS_WHLL , MS_WHLD , MS_WHLU , MS_WHLR , KC_DEL ,
                                                          XXXXXXX ,     XXXXXXX                                        ,
                      _______            , _______      , _______ ,     KC_ENT  , _______ , _______
),

//    ┌─────────┬──────────────┬──────────────┬──────────────┬─────────┐   ┌──────┬─────────┬─────────┬────────┬──────┐
//    │   esc   │   BR_LCBR    │   BR_LBRC    │   BR_LPRN    │ BR_EXLM │   │  no  │ BR_QUOT │ BR_DQUO │ BR_DLR │  no  │
//    ├─────────┼──────────────┼──────────────┼──────────────┼─────────┤   ├──────┼─────────┼─────────┼────────┼──────┤
//    │  kp_/   │ LALT_T(kp_*) │ LCTL_T(kp_-) │ LSFT_T(kp_+) │  kp_=   │   │ left │  down   │   up    │  rght  │ bspc │
//    ├─────────┼──────────────┼──────────────┼──────────────┼─────────┤   ├──────┼─────────┼─────────┼────────┼──────┤
//    │ BR_BSLS │   BR_RCBR    │   BR_RBRC    │   BR_RPRN    │ BR_AMPR │   │  no  │   no    │   no    │   no   │ del  │
//    └─────────┴──────────────┴──────────────┴──────────────┼─────────┤   ├──────┼─────────┴─────────┴────────┴──────┘
//                                                           │   no    │   │  no  │
//                             ┌──────────────┬──────────────┼─────────┤   ├──────┼─────────┬─────────┐
//                             │              │              │         │   │      │         │         │
//                             └──────────────┴──────────────┴─────────┘   └──────┴─────────┴─────────┘
[_EDIT] = LAYOUT(
  KC_ESC  , BR_LCBR         , BR_LBRC         , BR_LPRN         , BR_EXLM ,     XXXXXXX , BR_QUOT , BR_DQUO , BR_DLR  , XXXXXXX,
  KC_PSLS , LALT_T(KC_PAST) , LCTL_T(KC_PMNS) , LSFT_T(KC_PPLS) , KC_PEQL ,     KC_LEFT , KC_DOWN , KC_UP   , KC_RGHT , KC_BSPC,
  BR_BSLS , BR_RCBR         , BR_RBRC         , BR_RPRN         , BR_AMPR ,     XXXXXXX , XXXXXXX , XXXXXXX , XXXXXXX , KC_DEL ,
                                                                  XXXXXXX ,     XXXXXXX                                        ,
                              _______         , _______         , _______ ,     _______ , _______ , _______
),

//    ┌────────┬─────┬─────────┬─────┬─────┐   ┌─────┬────────┬────────┬────────┬─────┐
//    │  esc   │     │ ACUT_E  │     │     │   │     │ ACUT_U │ ACUT_I │ ACUT_O │     │
//    ├────────┼─────┼─────────┼─────┼─────┤   ├─────┼────────┼────────┼────────┼─────┤
//    │ ACUT_A │     │         │     │     │   │     │        │        │ EMAIL  │     │
//    ├────────┼─────┼─────────┼─────┼─────┤   ├─────┼────────┼────────┼────────┼─────┤
//    │        │     │ BR_CCED │     │     │   │     │        │        │        │     │
//    └────────┴─────┴─────────┴─────┼─────┤   ├─────┼────────┴────────┴────────┴─────┘
//                                   │ no  │   │ no  │
//                   ┌─────────┬─────┼─────┤   ├─────┼────────┬────────┐
//                   │         │     │     │   │     │        │        │
//                   └─────────┴─────┴─────┘   └─────┴────────┴────────┘
[_SNIPS] = LAYOUT(
  KC_ESC  , _______ , ACUT_E  , _______ , _______ ,     _______ , ACUT_U  , ACUT_I  , ACUT_O  , _______,
  ACUT_A  , _______ , _______ , _______ , _______ ,     _______ , _______ , _______ , EMAIL   , _______,
  _______ , _______ , BR_CCED , _______ , _______ ,     _______ , _______ , _______ , _______ , _______,
                                          XXXXXXX ,     XXXXXXX                                        ,
                      _______ , _______ , _______ ,     _______ , _______ , _______
)
};

//LCTL_T(BR_MINS), LSFT_T(BR_PLUS) BR_SLSH
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case LALT_T(BR_ASTR):
      if (record->tap.count && record->event.pressed) {
        tap_code16(BR_ASTR);
        return false;
      }
      break;
    case LCTL_T(BR_MINS):
      if (record->tap.count && record->event.pressed) {
        tap_code16(BR_MINS);
        return false;
      }
      break;
    case LSFT_T(BR_PLUS):
      if (record->tap.count && record->event.pressed) {
        tap_code16(BR_PLUS);
        return false;
      }
      break;
    case LT(0,KC_V):
      if (!record->tap.count && record->event.pressed) {
        tap_code16(C(KC_V));
        return false;
      }
      return true;
    case LT(0,BR_SLSH):
      if (!record->tap.count && record->event.pressed) {
        tap_code16(BR_SCLN);
        return false;
      }
      return true;
    case LT(0,KC_I): // Ins when holding I
      if (!record->tap.count && record->event.pressed) {
        tap_code16(KC_INS);
        return false;
      }
      return true;
    case ACUT_A:
      if (record->event.pressed) {
        if (get_mods() & MOD_MASK_SHIFT) {
          del_mods(MOD_MASK_SHIFT);
          tap_code16(KC_LBRC);
          tap_code16(S(KC_A));
        } else {
          tap_code16(BR_ACUT);
          tap_code16(KC_A);
        }
      }
      break;
    case ACUT_E:
      if (record->event.pressed) {
        if (get_mods() & MOD_MASK_SHIFT) {
          del_mods(MOD_MASK_SHIFT);
          tap_code16(KC_LBRC);
          tap_code16(S(KC_E));
        } else {
          tap_code16(BR_ACUT);
          tap_code16(KC_E);
        }
      }
      break;
    case ACUT_I:
      if (record->event.pressed) {
        if (get_mods() & MOD_MASK_SHIFT) {
          del_mods(MOD_MASK_SHIFT);
          tap_code16(KC_LBRC);
          tap_code16(S(KC_I));
        } else {
          tap_code16(BR_ACUT);
          tap_code16(KC_I);
        }
      }
      break;
    case ACUT_O:
      if (record->event.pressed) {
        if (get_mods() & MOD_MASK_SHIFT) {
          del_mods(MOD_MASK_SHIFT);
          tap_code16(KC_LBRC);
          tap_code16(S(KC_O));
        } else {
          tap_code16(BR_ACUT);
          tap_code16(KC_O);
        }
      }
      break;
    case ACUT_U:
      if (record->event.pressed) {
        if (get_mods() & MOD_MASK_SHIFT) {
          del_mods(MOD_MASK_SHIFT);
          tap_code16(KC_LBRC);
          tap_code16(S(KC_U));
        } else {
          tap_code16(BR_ACUT);
          tap_code16(KC_U);
        }
      }
      break;
    case EMAIL:
      if (record->event.pressed) {
        SEND_STRING("luciano@editoracubo.com.br");
      }
      break;
    case MY_ACUT:
      if (record->event.pressed) {
        tap_code16(BR_ACUT);
      }
      break;
    case MY_GRV:
      if (record->event.pressed) {
        tap_code16(BR_GRV);
      }
      break;
  }
  return true;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case LT(0,BR_SLSH):
        return 85;
    case LT(0,KC_I):
    case RALT_T(KC_6):
    case MY_ACUT:

    // Left hand
    case LSFT_T(KC_F):
    case LCTL_T(KC_D):
    case LALT_T(KC_S):

    case LT(_NAV,KC_SPC):
    case LT(_MUS,KC_TAB):

    // Right hand
    case RSFT_T(KC_J):
    case RCTL_T(KC_K):
    case RALT_T(KC_L):

    case RGUI_T(KC_ENT):
    case TD(TD_SPC_LAYERS):
    case MO(_FUNC):
    case MO(_FUNC2):
      return 300;
    default:
      return TAPPING_TERM;
  }
}

const uint16_t PROGMEM snips_combo[] = {RSFT_T(KC_J), RCTL_T(KC_K), RALT_T(KC_L), COMBO_END};
const uint16_t PROGMEM bracut_combo[] = {RGUI_T(KC_ENT), KC_H, COMBO_END};
const uint16_t PROGMEM bracut2_combo[] = {TD(TD_SPC_LAYERS), KC_H, COMBO_END};
const uint16_t PROGMEM brgrv_combo[] = {RGUI_T(KC_ENT), KC_Y, COMBO_END};
const uint16_t PROGMEM brgrv2_combo[] = {TD(TD_SPC_LAYERS), KC_Y, COMBO_END};
combo_t key_combos[COMBO_COUNT] = {
  COMBO(snips_combo, OSL(_SNIPS)),
  COMBO(bracut_combo, BR_ACUT),
  COMBO(bracut2_combo, BR_ACUT),
  COMBO(brgrv_combo, BR_GRV),
  COMBO(brgrv2_combo, BR_GRV)
};
