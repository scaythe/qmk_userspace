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
#include "bwpo_keycodes.h"

// QMK saves the base layer in the EEPROM as its bit in an 8-bit mask, so
// the base layers must be among the first eight layers. A change in the
// order of these layers can change the layer that the keyboard starts on.
enum id75_layers {
    _HOST,
    _BWPO,
    _BWPO_FOR_AZERTY,
    _BFA_SYMB,
    _QWERTY,
    _Q_SYMB,
    _NAVNUM,
    _FUNCTION,
    _BWPO_FUNCTION,
    _ADJUST,
};

// A Raise key pressed again while NavNum is latched activates the Function
// layer, and a third press returns to the base layer.
#define RAISE LA_LAYER(_NAVNUM)
#define FUNCTION LA_LAYER(_FUNCTION)
#define ADJUST MO(_ADJUST)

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
 * ,--------------------------------------------------------------------------------------------------------.
 * | Esc  |  1   |  2   |  3   |  4   |  5   |PrtScr| Lock | Play |  6   |  7   |  8   |  9   |  0   | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |  Q   |  W   |  E   |  R   |  T   | PgUp |Insert| Home |  Y   |  U   |  I   |  O   |  P   | Menu |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Bksp |  A   |  S   |  D   |  F   |  G   | PgDn |  Up  | End  |  H   |  J   |  K   |  L   |  ;   |Delete|
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |Shift |  Z   |  X   |  C   |  V   |  B   | Left | Down |Right |  N   |  M   |  ,   |  .   |  /   |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Raise | RAlt |Space |Enter | Caps |Space |Enter | RAlt |Raise | LAlt | GUI  | Ctrl |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_HOST] = LAYOUT_ortho_5x15(
  KC_ESC,   KC_1,    KC_2,     KC_3,  KC_4,     KC_5,   KC_PSCR, LOCK_SCREEN, KC_MPLY, KC_6,   KC_7,     KC_8,    KC_9,     KC_0,    KC_F13,
  KC_TAB,   KC_Q,    KC_W,     KC_E,  KC_R,     KC_T,   KC_PGUP, KC_INS,      KC_HOME, KC_Y,   KC_U,     KC_I,    KC_O,     KC_P,    KC_APP,
  KC_BSPC,  KC_A,    KC_S,     KC_D,  KC_F,     KC_G,   KC_PGDN, KC_UP,       KC_END,  KC_H,   KC_J,     KC_K,    KC_L,     KC_SCLN, KC_DEL,
  LA_LSFT,  KC_Z,    KC_X,     KC_C,  KC_V,     KC_B,   KC_LEFT, KC_DOWN,     KC_RGHT, KC_N,   KC_M,     KC_COMM, KC_DOT,   KC_SLSH, LA_RSFT,
  LA_LCTL,  KC_LGUI, LA_LALT,  RAISE, LA_RALT,  KC_SPC, KC_ENT,  KC_CAPS,     KC_SPC,  KC_ENT, LA_RALT,  RAISE,   LA_LALT,  KC_RGUI, LA_RCTL
),

/* bwpo
 * The keys of the host layer, for a host that uses the bwpo(ortho) xkb layout.
 * With this base layer, the bwpo function layer completes the Function layer.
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
 * | Ctrl | GUI  | LAlt |Raise |Symbol|Space |Enter | Caps |Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_BWPO_FOR_AZERTY] = LAYOUT_ortho_5x15(
  _______, S(KC_1), S(KC_2), S(KC_3), S(KC_4),             S(KC_5), _______, _______, _______, S(KC_6), S(KC_7),             S(KC_8), S(KC_9), S(KC_0), _______,
  _______, KC_B,    KC_Z,    KC_P,    KC_O,                KC_W,    _______, _______, _______, KC_SCLN, KC_V,                KC_D,    KC_L,    KC_J,    _______,
  _______, KC_Q,    KC_U,    KC_I,    KC_E,                KC_M,    _______, _______, _______, KC_C,    KC_T,                KC_S,    KC_R,    KC_N,    _______,
  _______, KC_3,    KC_Y,    KC_X,    S(KC_COMM),          KC_K,    _______, _______, _______, KC_4,    KC_A,                KC_G,    KC_H,    KC_F,    _______,
  _______, _______, _______, _______, LA_LAYER(_BFA_SYMB), _______, _______, _______, _______, _______, LA_LAYER(_BFA_SYMB), _______, _______, _______, _______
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
 * | Ctrl | GUI  | LAlt |Raise |Symbol|Space |Enter | Caps |Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_ortho_5x15(
  _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,           _______, _______, _______, KC_GRV,
  _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,           _______, _______, _______, _______,
  _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,           _______, _______, _______, _______,
  _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,           _______, _______, _______, _______,
  _______, _______, _______, _______, LA_LAYER(_Q_SYMB), _______, _______, _______, _______, _______, LA_LAYER(_Q_SYMB), _______, _______, _______, _______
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

/* NavNum
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | Esc  | Home |  Up  | End  | PgUp |      |      |      |NumLck|  7   |  8   |  9   |  /   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |SelAll| Left | Down |Right | PgDn |      |      |      |  -   |  4   |  5   |  6   |  0   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | Undo | Cut  | Copy |Paste | Redo |      |      |      |  ,   |  1   |  2   |  3   |  .   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      | Func |      |      |      |      |      |      |      | Func |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_NAVNUM] = LAYOUT_ortho_5x15(
  _______, _______,    _______, _______,  _______, _______, _______, _______, _______, _______, _______, _______,  _______, _______, _______,
  _______, KC_ESC,     KC_HOME, KC_UP,    KC_END,  KC_PGUP, _______, _______, _______, KC_NUM,  KC_KP_7, KC_KP_8,  KC_KP_9, KC_PSLS, _______,
  _______, SELECT_ALL, KC_LEFT, KC_DOWN,  KC_RGHT, KC_PGDN, _______, _______, _______, KC_PMNS, KC_KP_4, KC_KP_5,  KC_KP_6, KC_KP_0, _______,
  _______, KC_UNDO,    KC_CUT,  KC_COPY,  KC_PSTE, KC_AGIN, _______, _______, _______, KC_PCMM, KC_KP_1, KC_KP_2,  KC_KP_3, KC_PDOT, _______,
  _______, _______,    _______, FUNCTION, _______, _______, _______, _______, _______, _______, _______, FUNCTION, _______, _______, _______
),

/* Function (Raise twice)
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |Adjust|
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F1  |  F2  |  F3  |  F4  | Lock |      |      |      |PrtScr| XXXX | XXXX | XXXX |ScrLck|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F5  |  F6  |  F7  |  F8  | Play |      |      |      |Insert| XXXX | XXXX | XXXX | XXXX |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F9  | F10  | F11  | F12  | F13  |      |      |      | XXXX | XXXX | XXXX | XXXX | XXXX |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      | XXXX |      |      |      |      |      |      |      | XXXX |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_FUNCTION] = LAYOUT_ortho_5x15(
  _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______, _______, _______, ADJUST,
  _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   LOCK_SCREEN, _______, _______, _______, KC_PSCR, XXXXXXX, XXXXXXX, XXXXXXX, KC_SCRL, _______,
  _______, KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_MPLY,     _______, _______, _______, KC_INS,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
  _______, KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_F13,      _______, _______, _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
  _______, _______, _______, XXXXXXX, _______, _______,     _______, _______, _______, _______, _______, XXXXXXX, _______, _______, _______
),

/* bwpo function
 * Completes the Function layer on the bwpo base layer. The accented letters are
 * on US keys that the grid lacks, where the bwpo(ortho) xkb layout puts them.
 * Undo, Cut, Copy and Paste send Ctrl with the keys of z, x, c and v in this
 * layout, and Redo sends Ctrl and Shift with the key of z.
 * ,--------------------------------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |  Ô   |      |  Ù   |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |  Ê   |  Î   |  Û   |  Â   |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      | Redo |Paste | Copy | Cut  | Undo |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
 * `--------------------------------------------------------------------------------------------------------'
 */
[_BWPO_FUNCTION] = LAYOUT_ortho_5x15(
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,    _______,    _______,    _______,    _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          KC_BSLS,    _______,    KC_QUOT,    _______,    _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          KC_RBRC,    KC_LBRC,    KC_EQL,     KC_MINS,    _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, LCTL(LSFT(KC_T)), LCTL(KC_U), LCTL(KC_H), LCTL(KC_C), LCTL(KC_T), _______,
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,    _______,    _______,    _______,    _______
),

/* Adjust (Raise twice, then the top right key held)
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

// The BWPO A layer sends the AZERTY keycodes of the bwpo characters. With
// Shift, the `,`, `"`, `.` and `'` keys send the AZERTY keycodes of `;`,
// `!`, `:` and `?`, which bwpo puts on their shifted position.
#define BFA_SHIFT_OVERRIDE(key, replacement)              \
    ko_make_with_layers(MOD_MASK_SHIFT, key, replacement, \
                        1 << _BWPO_FOR_AZERTY)

const key_override_t bfa_semicolon_override =
    BFA_SHIFT_OVERRIDE(KC_M, KC_COMM);
const key_override_t bfa_exclamation_override =
    BFA_SHIFT_OVERRIDE(KC_3, KC_SLSH);
const key_override_t bfa_colon_override =
    BFA_SHIFT_OVERRIDE(S(KC_COMM), KC_DOT);
const key_override_t bfa_question_override =
    BFA_SHIFT_OVERRIDE(KC_4, S(KC_M));

const key_override_t *key_overrides[] = {
    &bfa_semicolon_override,
    &bfa_exclamation_override,
    &bfa_colon_override,
    &bfa_question_override,
};

#define LAYER_BIT(layer) ((layer_state_t)1 << (layer))

static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer,
                                      uint8_t bwpo_layer);

layer_state_t layer_state_set_user(layer_state_t state) {
    return apply_bwpo_layer(state, _FUNCTION, _BWPO_FUNCTION);
}

// On the bwpo base layer, a bwpo layer applies together with the layer that
// it completes
static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer,
                                      uint8_t bwpo_layer) {
    if (get_highest_layer(default_layer_state) == _BWPO &&
        layer_state_cmp(state, layer))
        return state | LAYER_BIT(bwpo_layer);
    return state & ~LAYER_BIT(bwpo_layer);
}
