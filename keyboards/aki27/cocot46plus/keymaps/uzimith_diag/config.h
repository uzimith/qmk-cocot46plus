#pragma once

#include "../uzimith/config.h"

#define TRACKBALL_DIAG

// The diagnostic OLED output and the automatic mouse layer do not both fit.
#undef POINTING_DEVICE_AUTO_MOUSE_ENABLE

// Make room for the diagnostic OLED output.
#undef RGBLIGHT_EFFECT_RAINBOW_MOOD
