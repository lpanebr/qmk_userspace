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

#define COMBO_COUNT 5

// Synchronize RGB settings and delayed persistence with either USB half.
#define SPLIT_TRANSACTION_IDS_USER DRACULAD_RGB_SYNC
