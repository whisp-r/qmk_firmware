// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

   /*
   ENCODER, SWITCH, ENCODER
   SWITCH,  SWITCH, SWITCH
   */

   /* MEDIA CONTROL */
    [0] = LAYOUT(
        TO(1),     KC_MSTP,   KC_MUTE,
        KC_MPRV,   KC_MPLY,   KC_MNXT
    ),

    /* WINDOW/TAB CONTROL*/
    [1] = LAYOUT(
        TO(2),     		LGUI(KC_UP),    LGUI(KC_D),
        LGUI(KC_LEFT),	LGUI(KC_DOWN),  LGUI(KC_RIGHT)
    ),

    /* OS/APPS/WEB */
    [2] = LAYOUT(
        TO(0),   LCA(KC_DEL),   KC_WHOM,
        KC_MAIL,   KC_CALC,   KC_MYCM
    )
};
// clang-format on

enum my_keycodes {
    ALT_TAB_CCW = SAFE_RANGE,
    ALT_TAB_CW,
    CTL_TAB_CCW,
    CTL_TAB_CW,
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = {ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [1] = {ENCODER_CCW_CW(CTL_TAB_CCW, CTL_TAB_CW), ENCODER_CCW_CW(ALT_TAB_CCW, ALT_TAB_CW)},
    [2] = {ENCODER_CCW_CW(KC_BRID, KC_BRIU), ENCODER_CCW_CW(KC_WBAK, KC_WFWD)},
};
#endif

typedef struct {
    uint16_t       keycode;
    deferred_token token;
    uint16_t       delay;
} mod_encoder_t;

static mod_encoder_t alt_tab_state = {.keycode = KC_LALT, .token = INVALID_DEFERRED_TOKEN, .delay = 750};
static mod_encoder_t ctl_tab_state = {.keycode = KC_LCTL, .token = INVALID_DEFERRED_TOKEN, .delay = 750};

uint32_t release_mod_key_callback(uint32_t trigger_time, void *cb_arg) {
    mod_encoder_t *state = (mod_encoder_t *)cb_arg;
    unregister_code(state->keycode);
    state->token = INVALID_DEFERRED_TOKEN;
    return 0; // do not repeat
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case ALT_TAB_CCW:
            if (record->event.pressed) {
                if (!extend_deferred_exec(alt_tab_state.token, alt_tab_state.delay)) {
                    register_code16(alt_tab_state.keycode);
                    alt_tab_state.token = defer_exec(alt_tab_state.delay, release_mod_key_callback, &alt_tab_state);
                }
                tap_code16(S(KC_TAB));
                return false;
            }
        case ALT_TAB_CW:
            if (record->event.pressed) {
                if (!extend_deferred_exec(alt_tab_state.token, alt_tab_state.delay)) {
                    register_code16(alt_tab_state.keycode);
                    alt_tab_state.token = defer_exec(alt_tab_state.delay, release_mod_key_callback, &alt_tab_state);
                }
                tap_code16(KC_TAB);
                return false;
            }
        case CTL_TAB_CCW:
            if (record->event.pressed) {
                if (!extend_deferred_exec(ctl_tab_state.token, ctl_tab_state.delay)) {
                    register_code16(ctl_tab_state.keycode);
                    ctl_tab_state.token = defer_exec(ctl_tab_state.delay, release_mod_key_callback, &ctl_tab_state);
                }
                tap_code16(S(KC_TAB));
                return false;
            }
        case CTL_TAB_CW:
            if (record->event.pressed) {
                if (!extend_deferred_exec(ctl_tab_state.token, ctl_tab_state.delay)) {
                    register_code16(ctl_tab_state.keycode);
                    ctl_tab_state.token = defer_exec(ctl_tab_state.delay, release_mod_key_callback, &ctl_tab_state);
                }
                tap_code16(KC_TAB);
                return false;
            }
    }
    return true;
}
