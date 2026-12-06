/*
Copyright 2022 aki27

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

// Port of the keymap in uzimith/zmk-keyboard-cornix (config/cornix.keymap).

#include QMK_KEYBOARD_H
#include <stdio.h>
#include <stdlib.h>
#include "version.h"

enum layer_number {
    _BASE = 0,
    _WIN,      // OS overlay: left thumb GUI becomes CTRL for Windows
    _SYMBOL,
    _NUM,
    _FUNCTION, // SYMBOL + NUM
    _NAVI,
    _MOUSE,    // automatic mouse layer: on while the trackball moves
    _ADJUST    // SYMBOL + NAVI; must be the highest layer so it wins over both
};

enum custom_keycodes {
    CTL_TAB = SAFE_RANGE, // TAB; with WIN_LCTL held, switches apps with ALT+TAB
    WIN_LCTL,             // LCTRL that also releases the ALT held by CTL_TAB
    SCRL_HLD              // trackball scrolls while held (D+F and J+K combos)
};

// Home row mods
#define HM_A    LCTL_T(KC_A)
#define HM_S    LALT_T(KC_S)
#define HM_D    LGUI_T(KC_D)
#define HM_F    LSFT_T(KC_F)
#define HM_J    RSFT_T(KC_J)
#define HM_K    RGUI_T(KC_K)
#define HM_L    RALT_T(KC_L)
#define HM_SCLN RCTL_T(KC_SCLN)
#define HM_Z    LSFT_T(KC_Z)

// Symbol layer
#define HM_GRV  LCTL_T(KC_GRV)
#define HM_MINS LSFT_T(KC_MINS)
#define HM_TILD RSFT_T(KC_GRV)  // taps ~ (see process_record_user)
#define HM_PIPE RGUI_T(KC_BSLS) // taps | (see process_record_user)
#define HM_BSLS RALT_T(KC_BSLS)
#define HM_QUOT RCTL_T(KC_QUOT)

// Number layer
#define HM_1    LCTL_T(KC_1)
#define HM_2    LALT_T(KC_2)
#define HM_3    LGUI_T(KC_3)
#define HM_4    LSFT_T(KC_4)
#define HM_7    RSFT_T(KC_7)
#define HM_8    RGUI_T(KC_8)
#define HM_9    RALT_T(KC_9)
#define HM_0    RCTL_T(KC_0)

// Function layer
#define HM_HOME RSFT_T(KC_HOME)
#define HM_PGUP RGUI_T(KC_PGUP)

// Thumbs
#define NAV_LN2 LT(_NAVI, KC_LNG2)
#define SYM_SPC LT(_SYMBOL, KC_SPC)
#define NAV_LN1 LT(_NAVI, KC_LNG1)
#define NAV_DOT LT(_NAVI, KC_DOT)
#define MO_NUM  MO(_NUM)

#define TAB_PRV C(S(KC_TAB))
#define TAB_NXT C(KC_TAB)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_BASE] = LAYOUT(
       KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                                          KC_Y,    KC_U,    KC_I,    KC_O,    KC_P, KC_BSPC,
      XXXXXXX,    HM_A,    HM_S,    HM_D,    HM_F,    KC_G,                                          KC_H,    HM_J,    HM_K,    HM_L, HM_SCLN,  KC_ENT,
      XXXXXXX,    HM_Z,    KC_X,    KC_C,    KC_V,    KC_B,                                          KC_N,    KC_M, KC_COMM, NAV_DOT, KC_SLSH, KC_MINS,
                        KC_LGUI, NAV_LN2, SYM_SPC,  MO_NUM, KC_MS_BTN1,             KC_MS_BTN1,  MO_NUM, SYM_SPC, NAV_LN1, KC_RGUI,
                                                                 KC_VOLD, KC_MUTE,    KC_VOLU, XXXXXXX, XXXXXXX, XXXXXXX
    ),
  [_WIN] = LAYOUT(
      CTL_TAB, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, _______,
      _______, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, _______,
      _______, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, _______,
                       WIN_LCTL, _______, _______, _______,    _______,                _______, _______, _______, _______, _______,
                                                                 _______, _______,    _______, _______, _______, _______
    ),
  [_SYMBOL] = LAYOUT(
      XXXXXXX, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,                                       KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, XXXXXXX,
      XXXXXXX,  HM_GRV, KC_LALT, KC_LGUI, HM_MINS, KC_PLUS,                                        KC_EQL, HM_TILD, HM_PIPE, HM_BSLS, HM_QUOT, XXXXXXX,
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                       KC_DQUO, KC_QUOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                        XXXXXXX, _______, _______, _______,    _______,                _______, _______, _______,    KC_1, XXXXXXX,
                                                                 _______, _______,    _______, _______, _______, _______
    ),
  [_NUM] = LAYOUT(
      _______, _______, _______, _______, _______, _______,                                       XXXXXXX, XXXXXXX, KC_ASTR, XXXXXXX, XXXXXXX, _______,
      _______,    HM_1,    HM_2,    HM_3,    HM_4,    KC_5,                                          KC_6,    HM_7,    HM_8,    HM_9,    HM_0, _______,
      _______, _______, _______, _______, KC_MINS, KC_PLUS,                                        KC_EQL, _______, _______, _______, _______, _______,
                        _______, _______, _______, _______,    _______,                _______, _______, _______,    KC_2, XXXXXXX,
                                                                 _______, _______,    _______, _______, _______, _______
    ),
  [_FUNCTION] = LAYOUT(
      _______,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                                         KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,
      _______, _______, _______, KC_PSCR, KC_SCRL, KC_PAUS,                                        KC_INS, HM_HOME, HM_PGUP, _______, _______,  KC_F12,
      _______, _______, _______, _______, _______, _______,                                        KC_DEL,  KC_END, KC_PGDN, _______, _______, _______,
                        _______, _______, _______, _______,    _______,                _______, _______, _______,    KC_3, _______,
                                                                 _______, _______,    _______, _______, _______, _______
    ),
  // The Bluetooth keys of the Cornix have no use on a wired board; their
  // place is taken by the bootloader, RGB and trackball settings.
  [_ADJUST] = LAYOUT(
      QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, RGB_TOG,                                       SCRL_TO,  CPI_SW, SCRL_SW, ROT_L15, ROT_R15, XXXXXXX,
      KC_CAPS, XXXXXXX, RGB_VAI, RGB_SAI, RGB_HUI, RGB_MOD,                                       SCRL_MO, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
      XXXXXXX, XXXXXXX, RGB_VAD,TG(_WIN), RGB_HUD,RGB_RMOD,                                       SCRL_IN, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                        XXXXXXX, XXXXXXX, XXXXXXX, _______,    XXXXXXX,                XXXXXXX, _______, XXXXXXX,    KC_4, XXXXXXX,
                                                                 _______, _______,    _______, _______, _______, _______
    ),
  [_NAVI] = LAYOUT(
      _______, TAB_PRV, TAB_NXT, KC_BSPC,  KC_DEL, XXXXXXX,                                       _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
      XXXXXXX, KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT, _______,                                       KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT, KC_RCTL, XXXXXXX,
      XXXXXXX, _______, KC_PGDN, KC_PGUP, XXXXXXX, _______,                                       _______, KC_PGDN, KC_PGUP, XXXXXXX, XXXXXXX, XXXXXXX,
                        _______, _______, _______, _______,    _______,                _______, _______, _______,    KC_5, XXXXXXX,
                                                                 _______, _______,    _______, _______, _______, _______
    ),
  // Only the mouse keys; everything else falls through, so typing and
  // shortcuts work as usual right after moving the ball.
  [_MOUSE] = LAYOUT(
      _______, _______, _______, _______, _______, _______,                                       _______, _______, _______, _______, _______, _______,
      _______, _______, _______, KC_MS_BTN2, KC_MS_BTN1, _______,                                 _______, KC_MS_BTN1, KC_MS_BTN2, _______, _______, _______,
      _______, _______, KC_MS_BTN3, KC_MS_BTN4, KC_MS_BTN5, _______,                              _______, KC_MS_BTN5, KC_MS_BTN4, KC_MS_BTN3, _______, _______,
                        _______, _______, _______, _______,    _______,                _______, _______, _______, _______, _______,
                                                                 _______, _______,    _______, _______, _______, _______
    )
};

// The encoder scrolls vertically. The movement is added to the next trackball
// report (see pointing_device_task_user); an encoder map and mouse keys do not
// fit in the ATmega32U4.
static int8_t encoder_scroll = 0;
#ifdef TRACKBALL_DIAG
static int16_t diag_encoder = 0; // detents seen: clockwise minus counterclockwise
#endif

bool encoder_update_user(uint8_t index, bool clockwise) {
    encoder_scroll += clockwise ? -ENCODER_SCROLL_STEP : ENCODER_SCROLL_STEP;
#ifdef TRACKBALL_DIAG
    diag_encoder += clockwise ? 1 : -1;
#endif
    return false;
}

// Combos are matched against the base layer keycodes (COMBO_ONLY_FROM_LAYER).
enum combos {
    CB_LCBR,
    CB_RCBR,
    CB_LPRN,
    CB_RPRN,
    CB_LBRC,
    CB_RBRC,
    CB_ESC,
    CB_TAB,
    CB_SCROLL,   // D+F; this and the next are also active on the mouse layer
    CB_SCROLL_R  // J+K
};

const uint16_t PROGMEM cb_lcbr[]   = {KC_E, KC_R, COMBO_END};
const uint16_t PROGMEM cb_rcbr[]   = {KC_U, KC_I, COMBO_END};
const uint16_t PROGMEM cb_lprn[]   = {HM_F, KC_G, COMBO_END};
const uint16_t PROGMEM cb_rprn[]   = {KC_H, HM_J, COMBO_END};
const uint16_t PROGMEM cb_lbrc[]   = {KC_C, KC_V, COMBO_END};
const uint16_t PROGMEM cb_rbrc[]   = {KC_M, KC_COMM, COMBO_END};
const uint16_t PROGMEM cb_esc[]    = {KC_Q, KC_W, COMBO_END};
const uint16_t PROGMEM cb_tab[]    = {KC_W, KC_E, COMBO_END};
const uint16_t PROGMEM cb_scroll[] = {HM_D, HM_F, COMBO_END};
const uint16_t PROGMEM cb_scrl_r[] = {HM_J, HM_K, COMBO_END};

combo_t key_combos[] = {
    [CB_LCBR]   = COMBO(cb_lcbr, KC_LCBR),
    [CB_RCBR]   = COMBO(cb_rcbr, KC_RCBR),
    [CB_LPRN]   = COMBO(cb_lprn, KC_LPRN),
    [CB_RPRN]   = COMBO(cb_rprn, KC_RPRN),
    [CB_LBRC]   = COMBO(cb_lbrc, KC_LBRC),
    [CB_RBRC]   = COMBO(cb_rbrc, KC_RBRC),
    [CB_ESC]    = COMBO(cb_esc, KC_ESC),
    [CB_TAB]    = COMBO(cb_tab, KC_TAB),
    [CB_SCROLL] = COMBO(cb_scroll, SCRL_HLD),
    [CB_SCROLL_R] = COMBO(cb_scrl_r, SCRL_HLD),
};

uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    return combo_index >= CB_SCROLL ? COMBO_TERM_SCROLL : COMBO_TERM;
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    uint8_t layer = get_highest_layer(layer_state);
    if (combo_index >= CB_SCROLL && layer == _MOUSE) {
        return true;
    }
    return layer <= _WIN;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT)) {
        return 200;
    }
    return TAPPING_TERM;
}

static bool     hrm_idle     = true;
static uint16_t last_press   = 0;
static bool     alt_tab_held = false;
static uint8_t  mod_taps_down = 0; // home row mods physically held, decided or not

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_MOD_TAP(keycode)) {
        if (record->event.pressed) {
            mod_taps_down++;
        } else if (mod_taps_down) {
            mod_taps_down--;
        }
    }
    if (record->event.pressed) {
        if (IS_QK_MOD_TAP(keycode)) {
            hrm_idle = TIMER_DIFF_16(record->event.time, last_press) >= HRM_PRIOR_IDLE;
        }
#ifdef POINTING_DEVICE_AUTO_MOUSE_ENABLE
        // A shortcut right after moving the ball (Cmd+C, Shift+F...): with a
        // modifier held, the mouse layer steps aside so the key types what
        // it says. Click with the thumb button to add a modifier to a click.
        else if (layer_state_is(_MOUSE) && (get_mods() || mod_taps_down)) {
            layer_off(_MOUSE);
        }
#endif
        last_press = record->event.time;
    }
    return true;
}

// Home row mods: a key tapped while the mod-tap is held makes it a hold.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return IS_QK_MOD_TAP(keycode) && hrm_idle;
}

// Layer-taps become a hold as soon as another key is pressed.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return IS_QK_LAYER_TAP(keycode);
}

// Set while the D+F or J+K combo is held: the trackball scrolls at once, without
// waiting for a layer key to resolve as held.
static bool scroll_held = false;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SCRL_HLD:
            scroll_held = record->event.pressed;
            layer_state_set(layer_state);
            return false;

        case HM_TILD:
        case HM_PIPE:
            // Mod-taps cannot carry a shifted keycode, so send it by hand.
            if (record->tap.count) {
                if (record->event.pressed) {
                    tap_code16(S(QK_MOD_TAP_GET_TAP_KEYCODE(keycode)));
                }
                return false;
            }
            return true;

        case WIN_LCTL:
            if (record->event.pressed) {
                register_code(KC_LCTL);
            } else {
                unregister_code(KC_LCTL);
                if (alt_tab_held) {
                    unregister_code(KC_LALT);
                    alt_tab_held = false;
                }
            }
            return false;

        case CTL_TAB:
            if (record->event.pressed) {
                // First TAB with WIN_LCTL held: swap CTRL for a held ALT so
                // CTRL+TAB switches apps the way CMD+TAB does on macOS.
                if (get_mods() & MOD_BIT(KC_LCTL)) {
                    unregister_code(KC_LCTL);
                    register_code(KC_LALT);
                    alt_tab_held = true;
                }
                register_code(KC_TAB);
            } else {
                unregister_code(KC_TAB);
            }
            return false;
    }
    return true;
}

#ifdef TRACKBALL_DIAG
static uint16_t diag_xp = 0, diag_xn = 0, diag_yp = 0, diag_yn = 0;
#endif

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    mouse_report.v += encoder_scroll;
    encoder_scroll = 0;
#ifdef TRACKBALL_DIAG
    if (mouse_report.x > 0) diag_xp += mouse_report.x;
    if (mouse_report.x < 0) diag_xn -= mouse_report.x;
    if (mouse_report.y > 0) diag_yp += mouse_report.y;
    if (mouse_report.y < 0) diag_yn -= mouse_report.y;
#endif
    return mouse_report;
}

// VIA keeps the keymap in EEPROM and only replaces it with the one compiled
// in when the build date changes. Reset it after every new build instead, so
// a keymap change flashed on the same day takes effect without a manual
// EEPROM reset. (Changes made in Remap/VIA are lost on each flash either way.)
static uint32_t build_stamp(void) {
    const char *p = QMK_BUILDDATE; // "2026-12-01-17:27:00"
    return ((uint32_t)p[9] << 24) | ((uint32_t)p[12] << 16) | ((uint32_t)p[15] << 8) | (uint32_t)p[18] | ((uint32_t)(p[14] & 0x0F) << 4) | ((uint32_t)(p[17] & 0x0F) << 12);
}

void keyboard_post_init_user(void) {
    if (eeconfig_read_user() != build_stamp()) {
        eeconfig_update_user(build_stamp());
        dynamic_keymap_reset();
    }
#ifdef POINTING_DEVICE_AUTO_MOUSE_ENABLE
    set_auto_mouse_enable(true);
#endif
}

#ifdef POINTING_DEVICE_AUTO_MOUSE_ENABLE
_Static_assert(_MOUSE == AUTO_MOUSE_DEFAULT_LAYER, "AUTO_MOUSE_DEFAULT_LAYER must be the mouse layer");

// Only cursor movement and mouse buttons turn the mouse layer on. Scrolling
// does not: not with the encoder, and not with the trackball while the
// symbol or number layer is held.
bool auto_mouse_activation(report_mouse_t mouse_report) {
    static int16_t moved_x = 0, moved_y = 0;

    if (cocot_get_scroll_mode()) {
        return false;
    }
    moved_x += mouse_report.x;
    moved_y += mouse_report.y;
    if (abs(moved_x) > AUTO_MOUSE_THRESHOLD || abs(moved_y) > AUTO_MOUSE_THRESHOLD) {
        moved_x = 0;
        moved_y = 0;
        return true;
    }
    return mouse_report.buttons;
}
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
#ifdef POINTING_DEVICE_AUTO_MOUSE_ENABLE
    // Pressing symbol or number right after moving the ball: drop the mouse
    // layer unless a mouse button is held. Otherwise it would sit on top and
    // keep the trackball from scrolling.
    if ((state & ((layer_state_t)1 << _SYMBOL | (layer_state_t)1 << _NUM)) && get_auto_mouse_key_tracker() <= 0) {
        state &= ~((layer_state_t)1 << _MOUSE);
    }
#endif
    state = update_tri_layer_state(state, _SYMBOL, _NUM, _FUNCTION);
    state = update_tri_layer_state(state, _SYMBOL, _NAVI, _ADJUST);

    // The trackball scrolls while the symbol (space) or number layer is
    // held.
    uint8_t layer = get_highest_layer(state);
    cocot_set_scroll_mode(scroll_held || layer == _SYMBOL || layer == _NUM);

    switch (get_highest_layer(state)) {
    case _WIN:
        rgblight_sethsv_range(HSV_CYAN, 0, 2);
        break;
    case _SYMBOL:
        rgblight_sethsv_range(HSV_BLUE, 0, 2);
        break;
    case _NUM:
        rgblight_sethsv_range(HSV_RED, 0, 2);
        break;
    case _FUNCTION:
        rgblight_sethsv_range(HSV_YELLOW, 0, 2);
        break;
    case _ADJUST:
        rgblight_sethsv_range(HSV_ORANGE, 0, 2);
        break;
    case _NAVI:
        rgblight_sethsv_range(HSV_GREEN, 0, 2);
        break;
    case _MOUSE:
        rgblight_sethsv_range(HSV_PURPLE, 0, 2);
        break;
    default:
        rgblight_sethsv_range(0, 0, 0, 0, 2);
        break;
    }
    rgblight_set_effect_range(2, 10);
    return state;
}

#ifdef OLED_ENABLE
extern uint16_t cpi_array[];
extern uint16_t scrl_div_array[];
extern uint16_t angle_array[];

// One fixed-width, NUL-terminated name per layer, in layer order.
static const char PROGMEM layer_names[] = "Base \0Win  \0Sym  \0Num  \0Func \0Navi \0Mouse\0Adj  ";

#ifdef TRACKBALL_DIAG
// Diagnostic build (keymap uzimith_diag). The OLED shows, instead of the logo:
//   ID 12 01 26 E   0   sensor ID registers (expected 12 01 26) and how many
//                       times they read back as anything else
//   Q 12  ENC    3      surface quality reported by the sensor; encoder
//                       detents seen (clockwise minus counterclockwise)
//   X +  123 -   45     cursor movement right / left
//   Y +  123 -   45     cursor movement down / up

bool oled_task_user(void) {
    static uint16_t last_read = 0;
    static uint16_t errors    = 0;
    static uint8_t  id[3]     = {0};
    static uint8_t  squal     = 0;
    char            buf[22];

    if (timer_elapsed(last_read) > 100) {
        last_read = timer_read();
        id[0]     = adns5050_read_reg(0x00); // product ID
        id[1]     = adns5050_read_reg(0x01); // revision ID
        id[2]     = adns5050_read_reg(0x3e); // product ID 2
        squal     = adns5050_read_reg(0x05); // SQUAL
        if (id[0] != 0x12 || id[1] != 0x01 || id[2] != 0x26) {
            errors++;
        }
    }
    snprintf(buf, sizeof(buf), "ID %02X %02X %02X E%4u  ", id[0], id[1], id[2], errors);
    oled_write_ln(buf, false);
    snprintf(buf, sizeof(buf), "Q%3u  ENC%5d", squal, diag_encoder);
    oled_write_ln(buf, false);
    snprintf(buf, sizeof(buf), "X +%5u -%5u", diag_xp, diag_xn);
    oled_write_ln(buf, false);
    snprintf(buf, sizeof(buf), "Y +%5u -%5u", diag_yp, diag_yn);
    oled_write(buf, false);
    return false;
}
#else
// Writes "/" and then a number, right-aligned to `width` characters. Done by
// hand because pulling in printf costs more flash than the ATmega32U4 has left.
static void oled_write_field(int16_t value, uint8_t width) {
    char     buf[7];
    uint8_t  i        = sizeof(buf) - 1;
    bool     negative = value < 0;
    uint16_t v        = negative ? -value : value;

    buf[i] = '\0';
    do {
        buf[--i] = '0' + v % 10;
        v /= 10;
    } while (v);
    if (negative) {
        buf[--i] = '-';
    }
    while (sizeof(buf) - 1 - i < width) {
        buf[--i] = ' ';
    }
    oled_write_char('/', false);
    oled_write(buf + i, false);
}

// Second OLED line: layer / cursor or scroll / CPI / scroll divider / angle.
bool oled_task_user(void) {
    render_logo();
    oled_write_char(' ', false);
    oled_write_P(layer_names + 6 * get_highest_layer(layer_state), false);
    oled_write_char('/', false);
    oled_write_char(cocot_get_scroll_mode() ? 'S' : 'C', false);
    oled_write_field(cpi_array[cocot_config.cpi_idx], 4);
    oled_write_field(scrl_div_array[cocot_config.scrl_div], 2);
    oled_write_field((int16_t)angle_array[cocot_config.rotation_angle], 3);
    return false;
}
#endif // TRACKBALL_DIAG
#endif
