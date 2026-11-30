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
#define COMBO_ONLY_FROM_LAYER 0
#define COMBO_SHOULD_TRIGGER

// Firmware size savings.
#define NO_ACTION_ONESHOT
#define LAYER_STATE_8BIT
#undef RGBLIGHT_EFFECT_RAINBOW_SWIRL
#undef RGBLIGHT_EFFECT_STATIC_GRADIENT

// The keyboard rotates the sensor report by 180 degrees. On this unit the
// cursor then moves opposite to the ball on both axes, so turn that off.
#undef POINTING_DEVICE_ROTATION_180
