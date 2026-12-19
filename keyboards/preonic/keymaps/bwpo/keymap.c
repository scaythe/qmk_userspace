/* Copyright 2015-2017 Jack Humbert
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

// The EEPROM holds the number of the saved base layer, so a change in the order
// of these layers can change the layer that the keyboard starts on
enum preonic_layers {
    _HOST,
    _BWPO,
    _BWPO_FOR_AZERTY,
    _BFA_SYMB,
    _QWERTY,
    _Q_SYMB,
    _LOWER,
    _BWPO_LOWER,
    _RAISE,
    _BWPO_RAISE,
    _ADJUST,
};

// Holding Lower then Raise, or Raise then Lower, activates the Adjust layer.
#define LOWER OSL(_LOWER)
#define RAISE OSL(_RAISE)
#define ADJUST MO(_ADJUST)

#define O_LSFT OSM(MOD_LSFT)
#define O_RSFT OSM(MOD_RSFT)
#define O_RALT OSM(MOD_RALT)

#define HOST DF(_HOST)
#define QWERTY DF(_QWERTY)
#define BWPO_FA DF(_BWPO_FOR_AZERTY)
#define BWPO DF(_BWPO)

#define SAVE_HO PDF(_HOST)
#define SAVE_QW PDF(_QWERTY)
#define SAVE_FA PDF(_BWPO_FOR_AZERTY)
#define SAVE_BW PDF(_BWPO)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* host
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  | Menu |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Bksp |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |Delete|
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Lower | RAlt |Space |Enter | RAlt |Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_HOST] = LAYOUT_preonic_grid( \
  KC_ESC,  KC_1,    KC_2,    KC_3,  KC_4,   KC_5,   KC_6,   KC_7,   KC_8,    KC_9,    KC_0,    KC_F13,  \
  KC_TAB,  KC_Q,    KC_W,    KC_E,  KC_R,   KC_T,   KC_Y,   KC_U,   KC_I,    KC_O,    KC_P,    KC_APP,  \
  KC_BSPC, KC_A,    KC_S,    KC_D,  KC_F,   KC_G,   KC_H,   KC_J,   KC_K,    KC_L,    KC_SCLN, KC_DEL,  \
  O_LSFT,  KC_Z,    KC_X,    KC_C,  KC_V,   KC_B,   KC_N,   KC_M,   KC_COMM, KC_DOT,  KC_SLSH, O_RSFT,  \
  KC_LCTL, KC_LGUI, KC_LALT, LOWER, O_RALT, KC_SPC, KC_ENT, O_RALT, RAISE,   KC_LALT, KC_RGUI, KC_RCTL  \
),

/* bwpo
 * The keys of the host layer, for a host that uses the bwpo(ortho) xkb layout.
 * With this base layer, the bwpo lower and bwpo raise layers complete the Lower
 * and Raise layers.
 */
[_BWPO] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______  \
),

/* bwpo for azerty
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |   B  |   W  |   P  |   O  |   Z  |   M  |   V  |   D  |   L  |   J  | Menu |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Bksp |   A  |   U  |   I  |   E  |   ,  |   C  |   T  |   S  |   R  |   N  |Delete|
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |Shift |   "  |   Y  |   X  |   .  |   K  |   '  |   Q  |   G  |   H  |   F  |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Lower |Symbol|Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_FOR_AZERTY] = LAYOUT_preonic_grid( \
  _______, S(KC_1), S(KC_2), S(KC_3), S(KC_4),        S(KC_5), S(KC_6), S(KC_7),        S(KC_8), S(KC_9), S(KC_0), _______, \
  _______, KC_B,    KC_Z,    KC_P,    KC_O,           KC_W,    KC_SCLN, KC_V,           KC_D,    KC_L,    KC_J,    _______, \
  _______, KC_Q,    KC_U,    KC_I,    KC_E,           KC_M,    KC_C,    KC_T,           KC_S,    KC_R,    KC_N,    _______, \
  _______, KC_3,    KC_Y,    KC_X,    S(KC_COMM),     KC_K,    KC_4,    KC_A,           KC_G,    KC_H,    KC_F,    _______, \
  _______, _______, _______, _______, OSL(_BFA_SYMB), _______, _______, OSL(_BFA_SYMB), _______, _______, _______, _______  \
),

/* bwpo for azerty symbols
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |   |  |   É  |   &  |   [  |   ]  |   €  |   =  |   %  |   ^  |   $  |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |   À  |   <  |   >  |   (  |   )  |   @  |   +  |   -  |   /  |   *  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |   \  |   {  |   }  |   È  |   ~  |      |      |   `  |   #  |   Ç  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |   _  |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BFA_SYMB] = LAYOUT_preonic_grid( \
  _______, _______,    _______,    _______,      _______,    _______,       _______,    _______,   _______,    _______,    _______, _______, \
  _______, ALGR(KC_6), KC_2,       KC_1,         ALGR(KC_5), ALGR(KC_MINS), ALGR(KC_E), KC_EQL,    S(KC_QUOT), KC_LBRC,    KC_RBRC, _______, \
  _______, KC_0,       KC_NUBS,    S(KC_NUBS),   KC_5,       KC_MINS,       ALGR(KC_0), S(KC_EQL), KC_6,       S(KC_DOT),  KC_NUHS, _______, \
  _______, ALGR(KC_8), ALGR(KC_4), ALGR(KC_EQL), KC_7,       ALGR(KC_2),    _______,    _______,   ALGR(KC_7), ALGR(KC_3), KC_9,    _______, \
  _______, _______,    _______,    _______,      _______,    KC_8,          _______,    _______,   _______,    _______,    _______, _______  \
),

/* qwerty
 * ,-----------------------------------------------------------------------------------.
 * |  Esc |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  | Menu |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Bksp |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |Delete|
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Lower |Symbol|Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______,      _______, _______, _______,      _______, _______, _______, KC_GRV,  \
  _______, _______, _______, _______, _______,      _______, _______, _______,      _______, _______, _______, _______, \
  _______, _______, _______, _______, _______,      _______, _______, _______,      _______, _______, _______, _______, \
  _______, _______, _______, _______, _______,      _______, _______, _______,      _______, _______, _______, _______, \
  _______, _______, _______, _______, OSL(_Q_SYMB), _______, _______, OSL(_Q_SYMB), _______, _______, _______, _______  \
),

/* qwerty symbols
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   -  |   =  |   '  | nu\  |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   [  |   ]  |   \  | nu#  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_Q_SYMB] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, KC_MINS, KC_EQL,  KC_QUOT, KC_NUBS, _______, \
  _______, _______, _______, _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_BSLS, KC_NUHS, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______  \
),

/* Lower
 * ,-----------------------------------------------------------------------------------.
 * |  F13 |  F14 |  F15 |  F16 |  F17 |  F18 |  F19 |  F20 |  F21 |  F22 |  F23 |  F24 |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  F7  |  F8  |  F9  |  F10 |  F11 |  F12 |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      | XXXX | XXXX | XXXX | Play | Esc  | PgUp | Home |  Up  |  End |Insert|      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      | XXXX | XXXX | XXXX | XXXX |  F13 | PgDn | Left | Down |Right |PrtScr|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |Adjust|      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_LOWER] = LAYOUT_preonic_grid( \
  KC_F13,  KC_F14,     KC_F15,     KC_F16,     KC_F17,     KC_F18,  KC_F19,  KC_F20,  KC_F21,  KC_F22,  KC_F23,  KC_F24,  \
  KC_F1,   KC_F2,      KC_F3,      KC_F4,      KC_F5,      KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  \
  _______, XXXXXXX,    XXXXXXX,    XXXXXXX,    KC_MPLY,    KC_ESC,  KC_PGUP, KC_HOME, KC_UP,   KC_END,  KC_INS,  _______, \
  _______, XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    KC_F13,  KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, KC_PSCR, _______, \
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, ADJUST,  _______, _______, _______  \
),

/* bwpo lower
 * Completes the Lower layer on the bwpo base layer. Undo, Cut, Copy and Paste
 * send Ctrl with the keys of z, x, c and v in the bwpo(ortho) xkb layout.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      | Undo |  Cut | Copy |Paste |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_LOWER] = LAYOUT_preonic_grid( \
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______, \
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______, \
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______, \
  _______, LCTL(KC_T), LCTL(KC_C), LCTL(KC_H), LCTL(KC_U), _______, _______, _______, _______, _______, _______, _______, \
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______  \
),

/* Raise
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |      |      |      |      |      |      |NumLck|      |      |      | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |      |      |      |      |      |   *  |   7  |   8  |   9  |  -   | Menu |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Bksp |      |      |      |      |      |   /  |   4  |   5  |   6  |  +   |Delete|
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |Shift |      |      |      |      |      |   0  |   1  |   2  |   3  |Enter |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Adjust|Symbol|Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_RAISE] = LAYOUT_preonic_grid( \
  _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_NUM,  XXXXXXX, XXXXXXX, XXXXXXX, KC_F13,  \
  _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PAST, KC_KP_7, KC_KP_8, KC_KP_9, KC_PMNS, _______, \
  _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSLS, KC_KP_4, KC_KP_5, KC_KP_6, KC_PPLS, _______, \
  _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_KP_0, KC_KP_1, KC_KP_2, KC_KP_3, KC_PENT, _______, \
  _______, _______, _______, ADJUST,  _______, _______, _______, _______, _______, _______, _______, _______  \
),

/* bwpo raise
 * Completes the Raise layer on the bwpo base layer. The accented letters are on
 * US keys that the grid lacks, where the bwpo(ortho) xkb layout puts them.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |   Â  |   Û  |   Î  |   Ê  |   Ô  |      |      |      |      |      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |   Ù  |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_RAISE] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, KC_QUOT, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______  \
),

/* Adjust (Lower + Raise)
 * ,-----------------------------------------------------------------------------------.
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  F7  |  F8  |  F9  |  F10 |  F11 |  F12 |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | Boot | Debug| Audio|      |      |      |      |      |      |      |  Del |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      | Host | BWPO |BWPO A|QWERTY|      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |Save H|Save B|Save A|Save Q|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |             |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_ADJUST] = LAYOUT_preonic_grid( \
  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  \
  XXXXXXX, QK_BOOT, DB_TOGG, AU_TOGG, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_DEL,  \
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, HOST,    BWPO,    BWPO_FA, QWERTY,  XXXXXXX, \
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, SAVE_HO, SAVE_BW, SAVE_FA, SAVE_QW, XXXXXXX, \
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX  \
)
};
// clang-format on

// The BWPO A layer sends the AZERTY keycodes of the bwpo characters. With Shift,
// the `,`, `"`, `.` and `'` keys send the AZERTY keycodes of `;`, `!`, `:` and
// `?`, which bwpo puts on their shifted position.
#define BFA_SHIFT_OVERRIDE(key, replacement) ko_make_with_layers(MOD_MASK_SHIFT, key, replacement, 1 << _BWPO_FOR_AZERTY)

const key_override_t bfa_semicolon_override   = BFA_SHIFT_OVERRIDE(KC_M, KC_COMM);
const key_override_t bfa_exclamation_override = BFA_SHIFT_OVERRIDE(KC_3, KC_SLSH);
const key_override_t bfa_colon_override       = BFA_SHIFT_OVERRIDE(S(KC_COMM), KC_DOT);
const key_override_t bfa_question_override    = BFA_SHIFT_OVERRIDE(KC_4, S(KC_M));

const key_override_t *key_overrides[] = {
    &bfa_semicolon_override,
    &bfa_exclamation_override,
    &bfa_colon_override,
    &bfa_question_override,
};

#define LAYER_BIT(layer) ((layer_state_t)1 << (layer))

static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer, uint8_t bwpo_layer);
#ifdef AUDIO_ENABLE
static void play_layer_song(layer_state_t state);
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
    state = apply_bwpo_layer(state, _LOWER, _BWPO_LOWER);
    state = apply_bwpo_layer(state, _RAISE, _BWPO_RAISE);
#ifdef AUDIO_ENABLE
    play_layer_song(state);
#endif
    return state;
}

// On the bwpo base layer, a bwpo layer applies together with the layer that it
// completes
static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer, uint8_t bwpo_layer) {
    if (get_highest_layer(default_layer_state) == _BWPO && layer_state_cmp(state, layer)) return state | LAYER_BIT(bwpo_layer);
    return state & ~LAYER_BIT(bwpo_layer);
}

#ifdef AUDIO_ENABLE
// Plays a short sound when a Lower, Raise, Adjust or symbol layer, or a one-shot
// modifier, is activated or released

#    define SYMBOL_LAYERS (LAYER_BIT(_Q_SYMB) | LAYER_BIT(_BFA_SYMB))
#    define SIGNALED_LAYERS (LAYER_BIT(_LOWER) | LAYER_BIT(_RAISE) | LAYER_BIT(_ADJUST) | SYMBOL_LAYERS)

static float adjust_on_song[][2]        = SONG(S__NOTE(_C6));
static float raise_on_song[][2]         = SONG(S__NOTE(_G5));
static float symbols_on_song[][2]       = SONG(S__NOTE(_E5));
static float lower_on_song[][2]         = SONG(S__NOTE(_C5));
static float layer_off_song[][2]        = SONG(S__NOTE(_C4));
static float oneshot_mods_on_song[][2]  = SONG(S__NOTE(_A5), S__NOTE(_A5));
static float oneshot_mods_off_song[][2] = SONG(S__NOTE(_A4));

static bool layers_turned_on(layer_state_t before, layer_state_t after, layer_state_t layers);
static bool layers_turned_off(layer_state_t before, layer_state_t after, layer_state_t layers);

static void play_layer_song(layer_state_t state) {
    if (layers_turned_on(layer_state, state, LAYER_BIT(_ADJUST)))
        PLAY_SONG(adjust_on_song);
    else if (layers_turned_on(layer_state, state, LAYER_BIT(_RAISE)))
        PLAY_SONG(raise_on_song);
    else if (layers_turned_on(layer_state, state, LAYER_BIT(_LOWER)))
        PLAY_SONG(lower_on_song);
    else if (layers_turned_on(layer_state, state, SYMBOL_LAYERS))
        PLAY_SONG(symbols_on_song);
    else if (layers_turned_off(layer_state, state, SIGNALED_LAYERS))
        PLAY_SONG(layer_off_song);
}

void oneshot_mods_changed_user(uint8_t mods) {
    if (mods)
        PLAY_SONG(oneshot_mods_on_song);
    else
        PLAY_SONG(oneshot_mods_off_song);
}

static bool layers_turned_on(layer_state_t before, layer_state_t after, layer_state_t layers) {
    return (~before & after & layers) != 0;
}

static bool layers_turned_off(layer_state_t before, layer_state_t after, layer_state_t layers) {
    return (before & ~after & layers) != 0;
}
#endif
