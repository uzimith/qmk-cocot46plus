#pragma once

// Home row mods: ctrl/alt/gui resolve after 250 ms, shift after 200 ms
// (see get_tapping_term). A second tap within 200 ms repeats the tap keycode.
#undef TAPPING_TERM
#define TAPPING_TERM 250
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM 200
#define PERMISSIVE_HOLD_PER_KEY
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// A home row mod only resolves early as a hold if no other key was pressed
// in the 70 ms before it, so fast typing rolls stay taps.
#define HRM_PRIOR_IDLE 70

#define COMBO_TERM 30
// The D+F scroll combo is pressed on purpose, so it gets a longer window
// (see get_combo_term); the others sit on common letter pairs.
#define COMBO_TERM_PER_COMBO
#define COMBO_TERM_SCROLL 60
#define COMBO_ONLY_FROM_LAYER 0
#define COMBO_SHOULD_TRIGGER

// Firmware size savings.
#define NO_ACTION_ONESHOT
#define LAYER_STATE_8BIT
#undef RGBLIGHT_EFFECT_RAINBOW_SWIRL
#undef RGBLIGHT_EFFECT_STATIC_GRADIENT

// Moving the trackball turns on the mouse layer (layer 6), which has the
// mouse buttons under the left hand. It turns off again shortly after the
// ball stops.
#define POINTING_DEVICE_AUTO_MOUSE_ENABLE
#define AUTO_MOUSE_DEFAULT_LAYER 6

// One more layer than the keyboard's 7. LAYER_STATE_8BIT allows 8 at most,
// and 8 layers fill the ATmega32U4's EEPROM nearly to the end.
#undef DYNAMIC_KEYMAP_LAYER_COUNT
#define DYNAMIC_KEYMAP_LAYER_COUNT 8

// Wheel steps sent per encoder detent.
#define ENCODER_SCROLL_STEP 3
