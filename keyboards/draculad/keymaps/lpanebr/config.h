#pragma once
#define SPLIT_USB_DETECT
#undef LAYER_STATE_8BIT
#define LAYER_STATE_16BIT
// Lower Tapping term fixes my problem with quikly typing deadkeys
#define TAPPING_TERM 125
#define MK_COMBINED

// Try fixing homerow and LT keys to allow slow typing.
#define TAPPING_TERM_PER_KEY
// Try fixing lost ability to use modded deadkeys quikly.
#define PERMISSIVE_HOLD
#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD

#define COMBO_COUNT 5
