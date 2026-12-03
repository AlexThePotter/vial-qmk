// Copyright 2025 Dasky (@daskygit)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// clang-format off

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT(
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                             KC_6,    KC_7,    KC_8,    KC_9,   KC_0,    KC_GRV,
    KC_ESC,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                             KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,    KC_BSPC,
    KC_TAB,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                             KC_H,    KC_J,    KC_K,    KC_L,   KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_LBRC,        KC_RBRC, KC_N,    KC_M,    KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
                      KC_LGUI, KC_LALT, KC_LCTL, MO(1),   KC_ENT,         KC_SPC,  MO(2),   KC_RCTL, KC_RALT, KC_RGUI,
                    //Left Encoder Press                                           Right Encoder Press
                            KC_MUTE,                                                         KC_MPLY
  ),
  [1] = LAYOUT(
    _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                            KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
    KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                             KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_F12,
    _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                          KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,
    _______, KC_EQL,  KC_MINS, KC_PLUS, KC_LCBR, KC_RCBR, KC_MUTE,        KC_MPLY, KC_LBRC, KC_RBRC, KC_SCLN, KC_COLN, KC_BSLS, _______,
                      _______, _______, _______, _______, _______,        _______, MO(3),   _______, _______, _______,
                    //Left Encoder Press                                           Right Encoder Press
                            KC_MUTE,                                                         KC_MPLY
  ),
  [2] = LAYOUT(
    _______, _______, _______, _______, _______, _______,                          _______, _______, _______, _______, _______ ,_______,
    _______, KC_INS,  KC_PSCR, KC_APP,  XXXXXXX, XXXXXXX,                          KC_PGUP, XXXXXXX, KC_UP,   XXXXXXX, XXXXXXX, KC_BSPC,
    _______, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX, KC_CAPS,                          KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, KC_DEL,  XXXXXXX,
    _______, C(KC_Z), C(KC_X), C(KC_C), C(KC_V), XXXXXXX, _______,        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                      _______, _______, _______, MO(3),   _______,        _______, _______, _______, _______, _______,
                    //Left Encoder Press                                           Right Encoder Press
                            KC_MUTE,                                                         KC_MPLY
  ),
    [3] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX ,XXXXXXX, XXXXXXX, XXXXXXX,                          XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                          XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    RM_TOGG, RM_HUEU, RM_SATU, RM_VALU, XXXXXXX, XXXXXXX,                          XXXXXXX, KC_VOLD, KC_MUTE, KC_VOLU, XXXXXXX, XXXXXXX,
    RM_NEXT, RM_HUED, RM_SATD, RM_VALD, XXXXXXX, XXXXXXX, XXXXXXX,        XXXXXXX, XXXXXXX, KC_MPRV, KC_MPLY, KC_MNXT, XXXXXXX, XXXXXXX,
                      _______, _______, _______, _______, _______,        _______, _______, _______, _______, _______,
                    //Left Encoder Press                                           Right Encoder Press
                            KC_MUTE,                                                         KC_MPLY
  )
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
[0] = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT)},
[1] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS)},
[2] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS)},
[3] = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_TRNS, KC_TRNS)}
};
#endif
// clang-format on

#include "via.h"
#include "keypeek_layer_notify.h"

// Vial passes commands it doesn't recognise here. Let KeyPeek consume its
// subscribe/keepalive packets; anything else is reported as unhandled, as
// vial-qmk's default weak handler does.
void raw_hid_receive_kb(uint8_t *data, uint8_t length) {
    if (!keypeek_handle_command(data, length)) {
        data[0] = id_unhandled;
    }
}

// ---------------------------------------------------------------------------
// Per-layer RGB: base layer dark, other layers lit by key function group.
// Keycodes are read from the live (Vial-editable) keymap, so remapping a key
// in Vial recolours it automatically.
// ---------------------------------------------------------------------------

enum key_group { GRP_NONE, GRP_NAV, GRP_SYMBOL, GRP_NUMBER, GRP_FKEY, GRP_MOD, GRP_EDIT, GRP_MEDIA, GRP_LAYER, GRP_SPECIAL };

// Hue/saturation per group; brightness follows the RGB matrix brightness setting.
static const uint8_t group_hs[][2] = {
    [GRP_NAV]     = {85, 255},  // green
    [GRP_SYMBOL]  = {191, 255}, // purple
    [GRP_NUMBER]  = {128, 255}, // cyan
    [GRP_FKEY]    = {160, 255}, // blue
    [GRP_MOD]     = {43, 255},  // yellow
    [GRP_EDIT]    = {21, 255},  // orange (undo/cut/copy/paste etc.)
    [GRP_MEDIA]   = {213, 255}, // pink
    [GRP_LAYER]   = {0, 0},     // white
    [GRP_SPECIAL] = {0, 255},   // red (boot, RGB controls, caps, del...)
};

static enum key_group key_group_of(uint16_t kc) {
    if (kc == KC_TRNS || kc == KC_NO) return GRP_NONE;

    if (IS_QK_MODS(kc)) {
        uint8_t mods = QK_MODS_GET_MODS(kc);
        uint8_t base = QK_MODS_GET_BASIC_KEYCODE(kc);
        // Shift + number/punctuation (!, @, {, etc.) is a symbol.
        if ((mods & 0x0F) == MOD_LSFT && ((base >= KC_1 && base <= KC_0) || (base >= KC_MINS && base <= KC_SLSH))) return GRP_SYMBOL;
        return GRP_EDIT; // other shortcuts: C(KC_Z), C(KC_C)...
    }

    if (IS_QK_MOMENTARY(kc) || IS_QK_TO(kc) || IS_QK_TOGGLE_LAYER(kc) || IS_QK_LAYER_TAP_TOGGLE(kc) || IS_QK_ONE_SHOT_LAYER(kc) || IS_QK_DEF_LAYER(kc) || IS_QK_LAYER_TAP(kc)) return GRP_LAYER;
    if (kc == QK_BOOT || IS_QK_LIGHTING(kc)) return GRP_SPECIAL;

    switch (kc) {
        case KC_RIGHT: case KC_LEFT: case KC_DOWN: case KC_UP:
        case KC_HOME: case KC_END: case KC_PGUP: case KC_PGDN:
            return GRP_NAV;
        case KC_1 ... KC_0:
            return GRP_NUMBER;
        case KC_MINS ... KC_SLSH:
        case KC_NONUS_BACKSLASH:
            return GRP_SYMBOL;
        case KC_F1 ... KC_F12:
        case KC_F13 ... KC_F24:
            return GRP_FKEY;
        case KC_LCTL ... KC_RGUI:
            return GRP_MOD;
        case KC_AUDIO_MUTE ... KC_AUDIO_VOL_DOWN:
        case KC_MEDIA_NEXT_TRACK ... KC_MEDIA_EJECT:
        case KC_KB_MUTE ... KC_KB_VOLUME_DOWN:
            return GRP_MEDIA;
        case KC_CUT: case KC_COPY: case KC_PASTE: case KC_UNDO: case KC_AGIN:
            return GRP_EDIT;
        case KC_ESC: case KC_BSPC: case KC_DEL: case KC_INS: case KC_CAPS:
        case KC_PSCR: case KC_APP: case KC_ENT: case KC_TAB: case KC_SPC:
            return GRP_SPECIAL;
        default:
            return GRP_NONE; // letters and anything unclassified stay dark
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state | default_layer_state);

    // Start from black: on layer 0 everything stays off, and on other
    // layers keys with no group (or transparent/blank) stay off too.
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, 0, 0, 0);
    }
    if (layer == 0) return false;

    uint8_t val = rgb_matrix_get_val();
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED || led < led_min || led >= led_max) continue;

            enum key_group grp = key_group_of(keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col}));
            if (grp == GRP_NONE) continue;

            hsv_t hsv = {group_hs[grp][0], group_hs[grp][1], val};
            rgb_t rgb = hsv_to_rgb(hsv);
            rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
        }
    }
    return false;
}
