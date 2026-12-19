/* Copyright 2018 MechMerlin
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
enum id75_layers {
    _HOST,
    _BWPO,
    _BWPO_FOR_AZERTY,
    _BFA_SYMB,
    _QWERTY,
    _Q_SYMB,
    _LOWER,
    _BWPO_LOWER,
    _ADJUST,
};

#define LOWER OSL(_LOWER)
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

enum id75_keycodes {
    LOCK_SCREEN = SAFE_RANGE,
};

// Consumer usage that reports no consumer key pressed
#define NO_CONSUMER_USAGE 0

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* host
 * ,--------------------------------------------------------------------------------------------------------.
 * | Esc  |  1   |  2   |  3   |  4   |  5   |PrtScr| Lock | Play |  6   |  7   |  8   |  9   |  0   | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |  Q   |  W   |  E   |  R   |  T   | PgUp |Insert| Home |  Y   |  U   |  I   |  O   |  P   | Menu |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Bksp |  A   |  S   |  D   |  F   |  G   | PgDn |  Up  | End  |  H   |  J   |  K   |  L   |  ;   |Delete|
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |Shift |  Z   |  X   |  C   |  V   |  B   | Left | Down |Right |  N   |  M   |  ,   |  .   |  /   |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Lower | RAlt |Space |Enter | Caps |Space |Enter | RAlt |Lower | LAlt | GUI  | Ctrl |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_HOST] = LAYOUT_ortho_5x15(
  KC_ESC,  KC_1,    KC_2,    KC_3,  KC_4,   KC_5,   KC_PSCR, LOCK_SCREEN, KC_MPLY, KC_6,   KC_7,   KC_8,    KC_9,    KC_0,    KC_F13,
  KC_TAB,  KC_Q,    KC_W,    KC_E,  KC_R,   KC_T,   KC_PGUP, KC_INS,      KC_HOME, KC_Y,   KC_U,   KC_I,    KC_O,    KC_P,    KC_APP,
  KC_BSPC, KC_A,    KC_S,    KC_D,  KC_F,   KC_G,   KC_PGDN, KC_UP,       KC_END,  KC_H,   KC_J,   KC_K,    KC_L,    KC_SCLN, KC_DEL,
  O_LSFT,  KC_Z,    KC_X,    KC_C,  KC_V,   KC_B,   KC_LEFT, KC_DOWN,     KC_RGHT, KC_N,   KC_M,   KC_COMM, KC_DOT,  KC_SLSH, O_RSFT,
  KC_LCTL, KC_LGUI, KC_LALT, LOWER, O_RALT, KC_SPC, KC_ENT,  KC_CAPS,     KC_SPC,  KC_ENT, O_RALT, LOWER,   KC_LALT, KC_RGUI, KC_RCTL
),

/* bwpo
 * The keys of the host layer, for a host that uses the bwpo(ortho) xkb layout.
 * With this base layer, the bwpo lower layer completes the Lower layer.
 */
[_BWPO] = LAYOUT_ortho_5x15(
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
),

/* bwpo for azerty
 * ,--------------------------------------------------------------------------------------------------------.
 * | Esc  |  1   |  2   |  3   |  4   |  5   |PrtScr| Lock | Play |  6   |  7   |  8   |  9   |  0   | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |  B   |  W   |  P   |  O   |  Z   | PgUp |Insert| Home |  M   |  V   |  D   |  L   |  J   | Menu |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Bksp |  A   |  U   |  I   |  E   |  ,   | PgDn |  Up  | End  |  C   |  T   |  S   |  R   |  N   |Delete|
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |Shift |  "   |  Y   |  X   |  .   |  K   | Left | Down |Right |  '   |  Q   |  G   |  H   |  F   |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Lower |Symbol|Space |Enter | Caps |Space |Enter |Symbol|Lower | LAlt | GUI  | Ctrl |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_BWPO_FOR_AZERTY] = LAYOUT_ortho_5x15(
  _______, S(KC_1), S(KC_2), S(KC_3), S(KC_4),        S(KC_5), _______, _______, _______, S(KC_6), S(KC_7),        S(KC_8), S(KC_9), S(KC_0), _______,
  _______, KC_B,    KC_Z,    KC_P,    KC_O,           KC_W,    _______, _______, _______, KC_SCLN, KC_V,           KC_D,    KC_L,    KC_J,    _______,
  _______, KC_Q,    KC_U,    KC_I,    KC_E,           KC_M,    _______, _______, _______, KC_C,    KC_T,           KC_S,    KC_R,    KC_N,    _______,
  _______, KC_3,    KC_Y,    KC_X,    S(KC_COMM),     KC_K,    _______, _______, _______, KC_4,    KC_A,           KC_G,    KC_H,    KC_F,    _______,
  _______, _______, _______, _______, OSL(_BFA_SYMB), _______, _______, _______, _______, _______, OSL(_BFA_SYMB), _______, _______, _______, _______
),

/* bwpo for azerty symbols
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  |   |  É   |  &   |  [   |  ]   |      |      |      |  €   |  =   |  %   |  ^   |  $   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  À   |  <   |  >   |  (   |  )   |      |      |      |  @   |  +   |  -   |  /   |  *   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  \   |  {   |  }   |  È   |  ~   |      |      |      |      |      |  `   |  #   |  Ç   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |  _   |      |      |  _   |      |      |      |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_BFA_SYMB] = LAYOUT_ortho_5x15(
  _______, _______,    _______,    _______,      _______,    _______,       _______, _______, _______, _______,    _______,   _______,    _______,    _______, _______,
  _______, ALGR(KC_6), KC_2,       KC_1,         ALGR(KC_5), ALGR(KC_MINS), _______, _______, _______, ALGR(KC_E), KC_EQL,    S(KC_QUOT), KC_LBRC,    KC_RBRC, _______,
  _______, KC_0,       KC_NUBS,    S(KC_NUBS),   KC_5,       KC_MINS,       _______, _______, _______, ALGR(KC_0), S(KC_EQL), KC_6,       S(KC_DOT),  KC_NUHS, _______,
  _______, ALGR(KC_8), ALGR(KC_4), ALGR(KC_EQL), KC_7,       ALGR(KC_2),    _______, _______, _______, _______,    _______,   ALGR(KC_7), ALGR(KC_3), KC_9,    _______,
  _______, _______,    _______,    _______,      _______,    KC_8,          _______, _______, KC_8,    _______,    _______,   _______,    _______,    _______, _______
),

/* qwerty
 * ,--------------------------------------------------------------------------------------------------------.
 * | Esc  |  1   |  2   |  3   |  4   |  5   |PrtScr| Lock | Play |  6   |  7   |  8   |  9   |  0   |  `   |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |  Q   |  W   |  E   |  R   |  T   | PgUp |Insert| Home |  Y   |  U   |  I   |  O   |  P   | Menu |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Bksp |  A   |  S   |  D   |  F   |  G   | PgDn |  Up  | End  |  H   |  J   |  K   |  L   |  ;   |Delete|
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |Shift |  Z   |  X   |  C   |  V   |  B   | Left | Down |Right |  N   |  M   |  ,   |  .   |  /   |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Lower |Symbol|Space |Enter | Caps |Space |Enter |Symbol|Lower | LAlt | GUI  | Ctrl |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_ortho_5x15(
  _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______,      _______, _______, _______, KC_GRV,
  _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______,
  _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______,
  _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______,      _______, _______, _______, _______,
  _______, _______, _______, _______, OSL(_Q_SYMB), _______, _______, _______, _______, _______, OSL(_Q_SYMB), _______, _______, _______, _______
),

/* qwerty symbols
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |  -   |  =   |  '   | nu\  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |  [   |  ]   |  \   | nu#  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_Q_SYMB] = LAYOUT_ortho_5x15(
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_MINS, KC_EQL,  KC_QUOT, KC_NUBS, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_LBRC, KC_RBRC, KC_BSLS, KC_NUHS, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
),

/* Lower
 * ,--------------------------------------------------------------------------------------------------------.
 * | F13  | F14  | F15  | F16  | F17  | F18  |NumLck|Adjust| XXXX | F19  | F20  | F21  | F22  | F23  | F24  |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  7   |  8   |  9   |  F7  |  F8  |  F9  | F10  | F11  | F12  |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | XXXX | XXXX | XXXX | XXXX | XXXX |  4   |  5   |  6   | PgUp | Home |  Up  | End  | F13  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | XXXX | XXXX | XXXX | XXXX | XXXX |  1   |  2   |  3   | PgDn | Left | Down |Right | XXXX |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |  0   |      |      |      |      |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_LOWER] = LAYOUT_ortho_5x15(
  KC_F13,  KC_F14,  KC_F15,  KC_F16,  KC_F17,  KC_F18,  KC_NUM,  ADJUST,  XXXXXXX, KC_F19,  KC_F20,  KC_F21,  KC_F22,  KC_F23,  KC_F24,
  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_KP_7, KC_KP_8, KC_KP_9, KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
  _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_KP_4, KC_KP_5, KC_KP_6, KC_PGUP, KC_HOME, KC_UP,   KC_END,  KC_F13,  _______,
  _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_KP_1, KC_KP_2, KC_KP_3, KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, XXXXXXX, _______,
  _______, _______, _______, _______, _______, _______, _______, KC_KP_0, _______, _______, _______, _______, _______, _______, _______
),

/* bwpo lower
 * Completes the Lower layer on the bwpo base layer. The accented letters are on
 * US keys that the grid lacks, where the bwpo(ortho) xkb layout puts them.
 * Undo, Cut, Copy and Paste send Ctrl with the keys of z, x, c and v in this
 * layout.
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  Â   |  Û   |  Î   |  Ê   |  Ô   |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | Undo | Cut  | Copy |Paste |  Ù   |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_BWPO_LOWER] = LAYOUT_ortho_5x15(
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, KC_MINS,    KC_EQL,     KC_LBRC,    KC_RBRC,    KC_BSLS, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, LCTL(KC_T), LCTL(KC_C), LCTL(KC_H), LCTL(KC_U), KC_QUOT, _______, _______, _______, _______, _______, _______, _______, _______, _______,
  _______, _______,    _______,    _______,    _______,    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______
),

/* Adjust (Lower then the Adjust key)
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | Boot |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      | Host | BWPO |BWPO A|QWERTY|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |Save H|Save B|Save A|Save Q|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_ADJUST] = LAYOUT_ortho_5x15(
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  XXXXXXX, QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, HOST,    BWPO,    BWPO_FA, QWERTY,  XXXXXXX,
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, SAVE_HO, SAVE_BW, SAVE_FA, SAVE_QW, XXXXXXX,
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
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

layer_state_t layer_state_set_user(layer_state_t state) {
    return apply_bwpo_layer(state, _LOWER, _BWPO_LOWER);
}

// On the bwpo base layer, a bwpo layer applies together with the layer that it
// completes
static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer, uint8_t bwpo_layer) {
    if (get_highest_layer(default_layer_state) == _BWPO && layer_state_cmp(state, layer)) return state | LAYER_BIT(bwpo_layer);
    return state & ~LAYER_BIT(bwpo_layer);
}

// The Lock key sends the AL Terminal Lock/Screensaver usage of the Consumer page,
// which does not depend on the keyboard layout of the host. QMK has no keycode
// for this usage.
bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    if (keycode != LOCK_SCREEN) return true;

    if (record->event.pressed)
        host_consumer_send(AL_LOCK);
    else
        host_consumer_send(NO_CONSUMER_USAGE);
    return false;
}
