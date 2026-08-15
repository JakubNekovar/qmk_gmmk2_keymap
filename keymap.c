#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif

enum custom_keycodes {
    MATRIX_PROFILE_0 = SAFE_RANGE,
    MATRIX_PROFILE_1,
    MATRIX_PROFILE_2
};

typedef union {
  uint32_t raw;
  struct {
    unsigned int profile :2;
  };
} user_config_t;

user_config_t user_config = {.raw = 0};


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_ESC, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, KC_DEL, KC_MUTE, KC_CALC, KC_HOME, KC_END, KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINS, KC_EQL, KC_BSPC, KC_NUM, KC_PSLS, KC_PAST, KC_PMNS, KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LBRC, KC_RBRC, KC_ENT, KC_P7, KC_P8, KC_P9, KC_PPLS, KC_CAPS, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT, KC_NUHS, KC_P4, KC_P5, KC_P6, KC_LSFT, KC_NUBS, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT, KC_UP, KC_P1, KC_P2, KC_P3, KC_PENT, KC_LCTL, KC_LGUI, KC_LALT, KC_SPC, KC_RALT, MO(1), KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT, KC_P0, KC_PDOT),
    [1] = LAYOUT(QK_BOOT, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, UG_HUED, UG_HUEU, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, QK_LOCK, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, UG_SATD, UG_SATU, UG_SPDD, UG_SPDU, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, UG_VALU, MATRIX_PROFILE_0, MATRIX_PROFILE_1, MATRIX_PROFILE_2, KC_TRNS, KC_TRNS, UC_WIN, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_APP, UG_PREV, UG_VALD, UG_NEXT, UG_TOGG, KC_TRNS)
};

void user_profile_change(int profile) {
    user_config.profile = profile;

    switch (profile) {
        case 1:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(0, 255, 255); // red
            break;
        case 2:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_RAINBOW_MOVING_CHEVRON);
            rgb_matrix_sethsv_noeeprom(0, 255, 255);
            break;
        default:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(0, 0, 255);   // white
            break;
    }
    
    eeconfig_update_user(user_config.raw);
}

void keyboard_post_init_user(void) {
  // Read the user config from EEPROM
  user_config.raw = eeconfig_read_user();

  // Apply the saved profile
  user_profile_change(user_config.profile);
}

void eeconfig_init_user(void) {  // EEPROM is getting reset!
    user_config.raw = 0;
    user_config.profile = 0; // default profile
    eeconfig_update_user(user_config.raw); // Write default value to EEPROM

    rgb_matrix_enable(); // Enable matrix effects
    rgb_matrix_mode(RGB_MATRIX_SOLID_COLOR); // set to solid by default
    rgb_matrix_sethsv(0, 0, 255); // set to white by default
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
            case MATRIX_PROFILE_0:
                user_profile_change(0);
                return false;
            case MATRIX_PROFILE_1:
                user_profile_change(1);
                return false;
            case MATRIX_PROFILE_2:
                user_profile_change(2);
                return false;
        }
    }

    return true;
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (layer_state_is(1)) {
        RGB_MATRIX_INDICATOR_SET_COLOR(0, 255, 0, 0); // ESC - Bootloader
        RGB_MATRIX_INDICATOR_SET_COLOR(55, 255, 150, 0); // A, Hue -
        RGB_MATRIX_INDICATOR_SET_COLOR(56, 0, 128, 255); // S, Hue +
        RGB_MATRIX_INDICATOR_SET_COLOR(63, 0, 128, 255); // L, keylock
        RGB_MATRIX_INDICATOR_SET_COLOR(72, 255, 150, 0); // Y, Sat -
        RGB_MATRIX_INDICATOR_SET_COLOR(73, 0, 128, 255); // X, Sat +
        RGB_MATRIX_INDICATOR_SET_COLOR(74, 255, 150, 0); // C, Spd -
        RGB_MATRIX_INDICATOR_SET_COLOR(75, 0, 128, 255); // V, Spd +
        RGB_MATRIX_INDICATOR_SET_COLOR(83, 0, 128, 255); // Arrwow up, brightness +
        RGB_MATRIX_INDICATOR_SET_COLOR(84, 255, 255, 255); // NUM 1, RGB solid white
        RGB_MATRIX_INDICATOR_SET_COLOR(85, 255, 0, 0); // NUM 2, RGB solid red
        RGB_MATRIX_INDICATOR_SET_COLOR(86, 0, 0, 255); // NUM 3, RGB rainbow
        RGB_MATRIX_INDICATOR_SET_COLOR(94, 0, 128, 255); // Ctrl_R, Context Menu
        RGB_MATRIX_INDICATOR_SET_COLOR(96, 255, 150, 0); // Arrwow down, brightness -
        RGB_MATRIX_INDICATOR_SET_COLOR(95, 0, 0, 255); // Arrwow left, previous effect
        RGB_MATRIX_INDICATOR_SET_COLOR(97, 0, 0, 255); // Arrwow right, next effect
        RGB_MATRIX_INDICATOR_SET_COLOR(98, 0, 0, 255); // Num 0, RGB toggle
    }

    if (host_keyboard_led_state().caps_lock) {
        switch (user_config.profile) {
            case 0:
                RGB_MATRIX_INDICATOR_SET_COLOR(54, 255, 0, 0); // Caps red if base is white
                break;
            default:
                RGB_MATRIX_INDICATOR_SET_COLOR(54, 255, 255, 255); // Caps white
                break;
        }
    }

    if (!host_keyboard_led_state().num_lock) {
        switch (user_config.profile) {
            case 0:
                RGB_MATRIX_INDICATOR_SET_COLOR(32, 255, 0, 0); // Num red if base is white
                break;              
            default:
                RGB_MATRIX_INDICATOR_SET_COLOR(32, 255, 255, 255); // Num white
                break;
        }
    }

    return true;
}

#ifdef OTHER_KEYMAP_C
#    include OTHER_KEYMAP_C
#endif
