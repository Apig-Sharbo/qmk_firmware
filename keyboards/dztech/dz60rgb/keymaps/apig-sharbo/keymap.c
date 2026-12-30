#include QMK_KEYBOARD_H

// 1. Enums and Defines ====================================
enum custom_keycodes {
    TG_MACWIN = SAFE_RANGE, // Custom keycode for toggling
};

typedef union {
    uint32_t raw;
    struct {
        bool is_win_mode;
        bool is_socd_enabled;
    };
} user_config_t;

user_config_t user_config;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_ESC,         KC_1,    KC_2,            KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,         KC_EQL,  KC_BSPC,
        KC_TAB,         KC_Q,    KC_W,            KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC,         KC_RBRC, KC_BSLS,
        KC_LCTL,        KC_A,    KC_S,            KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,                  KC_ENT,
        KC_LSFT,                 KC_Z,            KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  RSFT_T(KC_SLSH), KC_UP,   KC_DEL,
        KC_LCTL, KC_LALT, KC_LGUI,                            KC_SPC,                                   KC_RCTL, MO(1),   KC_LEFT,         KC_DOWN, KC_RGHT
    ),
    [1] = LAYOUT(
        KC_GRV,   KC_F1,    KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,
        _______, TG_MACWIN, _______, _______, _______, _______, KC_CALC, _______, KC_INS,  _______, KC_PSCR, KC_SCRL, KC_PAUS, _______,
        KC_CAPS, _______,   SOCDTOG, _______, _______, _______, _______, _______, _______, _______, KC_HOME, KC_PGUP,          _______,
        _______,            KC_BRID, KC_BRIU, _______, _______, _______, NK_TOGG, _______,   MO(2), KC_END,  KC_PGDN, KC_VOLU, KC_MUTE,
        _______, _______,   _______,                           MO(3),                    KC_MPLY, _______, KC_MPRV, KC_VOLD, KC_MNXT
    ),
    [2] = LAYOUT(
        _______, KC_F13,  KC_F14,  KC_F15,  KC_F16,  KC_F17,  KC_F18,   KC_F19, KC_F20,   KC_F21, KC_F22,  KC_F23,  KC_F24,  KC_DEL,
        _______, RM_TOGG, _______, RM_HUEU, RM_HUED, RM_SATU, RM_SATD, RM_VALU, RM_VALD, RM_NEXT, _______, _______, _______, QK_BOOT,
        _______, _______, _______, _______, _______, _______, _______, _______, RM_SPDU, RM_SPDD, _______, _______,          EE_CLR,
        _______,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______,                            _______,                   _______, _______, _______, _______, _______
    ),
    [3] = LAYOUT(
        KC_NUM,  KC_PSLS, KC_PAST, KC_PMNS, KC_PPLS, _______, _______, _______, _______, KC_PSLS, KC_PAST, KC_PMNS, KC_PPLS, _______,
        _______, KC_P7,   KC_P8,   KC_P9,   _______, _______, _______, _______, KC_P7,   KC_P8,   KC_P9,   _______, _______, TO(0),
        _______, KC_P4,   KC_P5,   KC_P6,   _______, _______, _______, _______, KC_P4,   KC_P5,   KC_P6,   _______,          KC_PENT,
        _______,          KC_P1,   KC_P2,   KC_P3,   _______, _______, _______, _______, KC_P1,   KC_P2,   KC_P3,   _______, _______,
        _______, KC_P0,   KC_PDOT,                            KC_PENT,                   KC_P0,   KC_PDOT, _______, _______, _______
    )
};

// 4. Initialization
void keyboard_post_init_user(void) {
    // Read saved config from EEPROM
    user_config.raw = eeconfig_read_user();

    // If EEPROM is fresh/uninitialized, set defaults
    if (user_config.raw == 0) {
        user_config.is_win_mode = false; // Default to Mac
        user_config.is_socd_enabled = false;
        eeconfig_update_user(user_config.raw);
    }

    // Apply saved SOCD state to the module
    socd_cleaner_enabled = user_config.is_socd_enabled;
}

// 5. EEPROM Initialization (optional safety)
void eeconfig_init_user(void) {
    user_config.raw = 0;
    user_config.is_win_mode = false;
    user_config.is_socd_enabled = false;
    eeconfig_update_user(user_config.raw);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SOCDTOG: // SOCD toggle from module
            if (record->event.pressed) {
                // Update our EEPROM state to match the module's state
                // (the module already toggled socd_cleaner_enabled)
                user_config.is_socd_enabled = socd_cleaner_enabled;
                eeconfig_update_user(user_config.raw);
            }
            return true; // Let module handle the actual toggling

        case TG_MACWIN: // Your toggle hotkey
            if (record->event.pressed) {
                // Toggle the mode in the config struct
                user_config.is_win_mode = !user_config.is_win_mode;
                // Save to EEPROM
                eeconfig_update_user(user_config.raw);
            }
            return false;

        // Handle key swaps when in Mac mode
        case KC_LGUI: // Windows key/Command
            if (user_config.is_win_mode) {
                if (record->event.pressed) {
                    register_code(KC_LALT);
                } else {
                    unregister_code(KC_LALT);
                }
                return false;
            }
            break;

        case KC_LALT: // Alt key/Option
            if (user_config.is_win_mode) {
                if (record->event.pressed) {
                    register_code(KC_LGUI);
                } else {
                    unregister_code(KC_LGUI);
                }
                return false;
            }
            break;
    }
    return true;
}

// RGB Matrix Indicators ====================================
#ifdef RGB_MATRIX_ENABLE

// Define which LED index you want to use for mode indication
#define MODE_INDICATOR_LED 26 // Q key
#define SOCD_MODE_LED 38 // S key

bool rgb_matrix_indicators_user(void) {

    // SOCD mode indicator
    if (socd_cleaner_enabled) {
        rgb_matrix_set_color(SOCD_MODE_LED, 0x00, 0x7F, 0xFF); // Blue
    }

    // Only modify RGB when Windows mode is enabled
    if (user_config.is_win_mode) {
        // Windows mode - override with Blue color
        rgb_matrix_set_color(MODE_INDICATOR_LED, 0x00, 0x7F, 0xFF); // Blue
    }
    // When in Mac mode, don't modify any RGB - let the normal RGB effects continue

    return true;
}

#endif

// SOCD configuration
socd_cleaner_t socd_opposing_pairs[] = {
  {{KC_A, KC_D}, SOCD_CLEANER_LAST},
};
