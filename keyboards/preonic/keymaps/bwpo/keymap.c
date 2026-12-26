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
#include "bwpo_layers.h"
#include "layer_keys.h"
#include "latch_mods.h"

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
 * | Ctrl | GUI  | LAlt | RAlt |Space |Enter | Func |NavNum| RAlt | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_HOST] = LAYOUT_preonic_grid( \
  KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,   KC_5,   KC_6,     KC_7,   KC_8,    KC_9,    KC_0,    KC_F13,  \
  KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,   KC_T,   KC_Y,     KC_U,   KC_I,    KC_O,    KC_P,    KC_APP,  \
  KC_BSPC, KC_A,    KC_S,    KC_D,    KC_F,   KC_G,   KC_H,     KC_J,   KC_K,    KC_L,    KC_SCLN, KC_DEL,  \
  LA_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,   KC_B,   KC_N,     KC_M,   KC_COMM, KC_DOT,  KC_SLSH, LA_RSFT, \
  LA_LCTL, KC_LGUI, LA_LALT, LA_RALT, KC_SPC, KC_ENT, FUNCTION, NAVNUM, LA_RALT, LA_LALT, KC_RGUI, LA_RCTL  \
),

/* home row mods
 * Held, these keys of the host layer are modifiers.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |Shift | GUI  | Ctrl | Alt  |      |      | Alt  | Ctrl | GUI  |Shift |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_HOME_ROW_MODS] = LAYOUT_preonic_grid( \
  _______, _______,      _______,      _______,      _______,      _______, _______, _______,      _______,      _______,      _______,         _______, \
  _______, _______,      _______,      _______,      _______,      _______, _______, _______,      _______,      _______,      _______,         _______, \
  _______, LSFT_T(KC_A), LGUI_T(KC_S), LCTL_T(KC_D), LALT_T(KC_F), _______, _______, LALT_T(KC_J), LCTL_T(KC_K), LGUI_T(KC_L), RSFT_T(KC_SCLN), _______, \
  _______, _______,      _______,      _______,      _______,      _______, _______, _______,      _______,      _______,      _______,         _______, \
  _______, _______,      _______,      _______,      _______,      _______, _______, _______,      _______,      _______,      _______,         _______  \
),

/* bwpo
 * The keys of the host layer, for a host that uses the bwpo(ortho) xkb layout.
 * With this base layer, the bwpo NavNum layer completes the NavNum layer, and
 * the bwpo function layer completes the Function layer.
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
 * | Ctrl | GUI  | LAlt |Symbol|Space |Enter | Func |NavNum|Symbol| LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_FOR_AZERTY] = LAYOUT_preonic_grid( \
  _______, S(KC_1), S(KC_2), S(KC_3),             S(KC_4),    S(KC_5), S(KC_6), S(KC_7), S(KC_8),             S(KC_9), S(KC_0), _______, \
  _______, KC_B,    KC_Z,    KC_P,                KC_O,       KC_W,    KC_SCLN, KC_V,    KC_D,                KC_L,    KC_J,    _______, \
  _______, KC_Q,    KC_U,    KC_I,                KC_E,       KC_M,    KC_C,    KC_T,    KC_S,                KC_R,    KC_N,    _______, \
  _______, KC_3,    KC_Y,    KC_X,                S(KC_COMM), KC_K,    KC_4,    KC_A,    KC_G,                KC_H,    KC_F,    _______, \
  _______, _______, _______, LA_LAYER(_BFA_SYMB), _______,    _______, _______, _______, LA_LAYER(_BFA_SYMB), _______, _______, _______  \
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
 * |      |      |      |      |   _  |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BFA_SYMB] = LAYOUT_preonic_grid( \
  _______, _______,    _______,    _______,      _______,    _______,       _______,    _______,   _______,    _______,    _______, _______, \
  _______, ALGR(KC_6), KC_2,       KC_1,         ALGR(KC_5), ALGR(KC_MINS), ALGR(KC_E), KC_EQL,    S(KC_QUOT), KC_LBRC,    KC_RBRC, _______, \
  _______, KC_0,       KC_NUBS,    S(KC_NUBS),   KC_5,       KC_MINS,       ALGR(KC_0), S(KC_EQL), KC_6,       S(KC_DOT),  KC_NUHS, _______, \
  _______, ALGR(KC_8), ALGR(KC_4), ALGR(KC_EQL), KC_7,       ALGR(KC_2),    _______,    _______,   ALGR(KC_7), ALGR(KC_3), KC_9,    _______, \
  _______, _______,    _______,    _______,      KC_8,       _______,       _______,    _______,   _______,    _______,    _______, _______  \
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
 * | Ctrl | GUI  | LAlt |Symbol|Space |Enter | Func |NavNum|Symbol| LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______,           _______, _______, _______, _______, _______,           _______, _______, KC_GRV,  \
  _______, _______, _______, _______,           _______, _______, _______, _______, _______,           _______, _______, _______, \
  _______, _______, _______, _______,           _______, _______, _______, _______, _______,           _______, _______, _______, \
  _______, _______, _______, _______,           _______, _______, _______, _______, _______,           _______, _______, _______, \
  _______, _______, _______, LA_LAYER(_Q_SYMB), _______, _______, _______, _______, LA_LAYER(_Q_SYMB), _______, _______, _______  \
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

/* NavNum
 * The slash, the minus, the comma and the dot are on their Ergo-L keys, for a
 * host that uses Ergo-L. Held, 4, 5, 6 and 0 are Alt, Ctrl, GUI and Shift.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  Esc | Home |  Up  |  End | PgUp |   /  |   7  |   8  |   9  |NavLck|      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |SelAll| Left | Down |Right | PgDn |   -  |   4  |   5  |   6  |   0  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      | Undo |  Cut | Copy |Paste | Redo |   ,  |   1  |   2  |   3  |   .  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_NAVNUM] = LAYOUT_preonic_grid( \
  _______, _______,    _______, _______, _______, _______, _______, _______,      _______,      _______,      _______,      _______, \
  _______, KC_ESC,     KC_HOME, KC_UP,   KC_END,  KC_PGUP, KC_MINS, KC_7,         KC_8,         KC_9,         LAYER_LOCK,   _______, \
  _______, SELECT_ALL, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, KC_C,    LALT_T(KC_4), LCTL_T(KC_5), LGUI_T(KC_6), RSFT_T(KC_0), _______, \
  _______, KC_UNDO,    KC_CUT,  KC_COPY, KC_PSTE, KC_AGIN, KC_DOT,  KC_1,         KC_2,         KC_3,         KC_N,         _______, \
  _______, _______,    _______, _______, _______, _______, _______, _______,      _______,      _______,      _______,      _______  \
),

/* bwpo NavNum
 * Completes the NavNum layer on the bwpo base layer. The bwpo xkb layouts read
 * these keypad keys as the characters of the diagram, whatever Num Lock is.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   /  |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   -  |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   ,  |      |      |      |   .  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_NAVNUM] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, KC_PSLS, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, KC_PMNS, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, KC_PCMM, _______, _______, _______, KC_PDOT, _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______  \
),

/* bwpo for azerty NavNum
 * Completes the NavNum layer on the bwpo for azerty base layer. AZERTY puts the
 * digits on the shifted position of the digit row.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   /  |   7  |   8  |   9  |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   -  |   4  |   5  |   6  |   0  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   ,  |   1  |   2  |   3  |   .  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BFA_NAVNUM] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,    _______, \
  _______, _______, _______, _______, _______, _______, KC_PSLS, S(KC_7), S(KC_8), S(KC_9), _______,    _______, \
  _______, _______, _______, _______, _______, _______, KC_PMNS, S(KC_4), S(KC_5), S(KC_6), S(KC_0),    _______, \
  _______, _______, _______, _______, _______, _______, KC_M,    S(KC_1), S(KC_2), S(KC_3), S(KC_COMM), _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,    _______  \
),

/* qwerty NavNum
 * Completes the NavNum layer on the qwerty base layer.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   /  |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   -  |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |   ,  |      |      |      |   .  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_Q_NAVNUM] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, KC_SLSH, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, KC_MINS, _______, _______, _______, _______, _______, \
  _______, _______, _______, _______, _______, _______, KC_COMM, _______, _______, _______, KC_DOT,  _______, \
  _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______  \
),

/* Function
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |Adjust|
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F1  |  F2  |  F3  |  F4  | Lock |PrtScr| XXXX | XXXX | XXXX |ScrLck|      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |  F5  |  F6  |  F7  |  F8  | Play |Insert| LAlt | Ctrl | GUI  |Shift |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |  F9  |  F10 |  F11 |  F12 |  F13 | XXXX | XXXX | XXXX | XXXX | XXXX |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_FUNCTION] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, ADJUST,  \
  _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   LOCK_SCREEN, KC_PSCR, XXXXXXX, XXXXXXX, XXXXXXX, KC_SCRL, _______, \
  _______, KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_MPLY,     KC_INS,  KC_LALT, KC_LCTL, KC_LGUI, KC_RSFT, _______, \
  _______, KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_F13,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, \
  _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______  \
),

/* bwpo function
 * Completes the Function layer on the bwpo base layer. The accented letters are
 * on US keys that the grid lacks, where the bwpo(ortho) xkb layout puts them.
 * Undo, Cut, Copy and Paste send Ctrl with the keys of z, x, c and v in this
 * layout, and Redo sends Ctrl and Shift with the key of z. Held, the accented
 * letters of the home row are Alt, Ctrl, GUI and Shift.
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   Ô  |      |   Ù  |      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |   Ê  |   Î  |   Û  |   Â  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      | Redo |Paste | Copy |  Cut | Undo |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_FUNCTION] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______, _______,          _______,         _______,         _______,        _______,         _______, \
  _______, _______, _______, _______, _______, _______, _______,          KC_BSLS,         _______,         KC_QUOT,        _______,         _______, \
  _______, _______, _______, _______, _______, _______, _______,          LALT_T(KC_RBRC), LCTL_T(KC_LBRC), LGUI_T(KC_EQL), RSFT_T(KC_MINS), _______, \
  _______, _______, _______, _______, _______, _______, LCTL(LSFT(KC_T)), LCTL(KC_U),      LCTL(KC_H),      LCTL(KC_C),     LCTL(KC_T),      _______, \
  _______, _______, _______, _______, _______, _______, _______,          _______,         _______,         _______,        _______,         _______  \
),

/* Adjust (Function, then the top right key held)
 * ,-----------------------------------------------------------------------------------.
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |  F7  |  F8  |  F9  |  F10 |  F11 |  F12 |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      | Boot | Debug| Audio|      |      |      |      |      |      |      |  Del |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |      | HRM  |      |      | Host | BWPO |BWPO A|QWERTY|      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |Save H|Save B|Save A|Save Q|      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |             |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_ADJUST] = LAYOUT_preonic_grid( \
  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,         KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  \
  XXXXXXX, QK_BOOT, DB_TOGG, AU_TOGG, XXXXXXX,       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_DEL,  \
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, HOME_ROW_MODS, XXXXXXX, XXXXXXX, HOST,    BWPO,    BWPO_FA, QWERTY,  XXXXXXX, \
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,       XXXXXXX, XXXXXXX, SAVE_HO, SAVE_BW, SAVE_FA, SAVE_QW, XXXXXXX, \
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,       XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX  \
)
};
// clang-format on

#ifdef AUDIO_ENABLE
// Plays a note when a NavNum, Function, Adjust or symbol layer is
// activated, or when a modifier is latched, and a low note when it ends.
// When the latches expire, a C is followed by a low C. When layers are
// locked, a C is followed by a G.
//
// The notes stay at or below C5. With the dac_basic driver, B5 froze the
// keyboard after a few songs, while B4 played more than eighty times.

#    define SYMBOL_LAYERS (LAYER_BIT(_Q_SYMB) | LAYER_BIT(_BFA_SYMB))
#    define SIGNALED_LAYERS                                               \
        (LAYER_BIT(_NAVNUM) | LAYER_BIT(_FUNCTION) | LAYER_BIT(_ADJUST) | \
         SYMBOL_LAYERS)

static float navnum_on_song[][2]   = SONG(S__NOTE(_C4));
static float shift_on_song[][2]    = SONG(S__NOTE(_D4));
static float symbols_on_song[][2]  = SONG(S__NOTE(_E4));
static float ctrl_on_song[][2]     = SONG(S__NOTE(_F4));
static float function_on_song[][2] = SONG(S__NOTE(_G4));
static float alt_on_song[][2]      = SONG(S__NOTE(_A4));
static float ralt_on_song[][2]     = SONG(S__NOTE(_B4));
static float adjust_on_song[][2]   = SONG(S__NOTE(_C5));
static float off_song[][2]         = SONG(S__NOTE(_C3));

static float latches_expired_song[][2] = SONG(S__NOTE(_C4), S__NOTE(_C3));
static float layers_locked_song[][2]   = SONG(S__NOTE(_C4), S__NOTE(_G4));

static void play_layer_song(layer_state_t state);
static bool layers_turned_on(layer_state_t before, layer_state_t after,
                             layer_state_t layers);
static bool layers_turned_off(layer_state_t before, layer_state_t after,
                              layer_state_t layers);
static void play_mod_on_song(uint8_t mods);

layer_state_t layer_state_set_keymap(layer_state_t state) {
    play_layer_song(state);
    return state;
}

static void play_layer_song(layer_state_t state) {
    if (layers_turned_on(layer_state, state, LAYER_BIT(_ADJUST)))
        PLAY_SONG(adjust_on_song);
    else if (layers_turned_on(layer_state, state, LAYER_BIT(_FUNCTION)))
        PLAY_SONG(function_on_song);
    else if (layers_turned_on(layer_state, state, LAYER_BIT(_NAVNUM)))
        PLAY_SONG(navnum_on_song);
    else if (layers_turned_on(layer_state, state, SYMBOL_LAYERS))
        PLAY_SONG(symbols_on_song);
    else if (layers_turned_off(layer_state, state, SIGNALED_LAYERS))
        PLAY_SONG(off_song);
}

// All the latches expire together, so the layers and the modifiers play
// the same song
void latched_layers_expired_keymap(void) {
    PLAY_SONG(latches_expired_song);
}

void layers_locked_keymap(void) {
    PLAY_SONG(layers_locked_song);
}

// A modifier that is latched plays its note, and the end of a latch plays
// the low note
void latched_mods_changed_keymap(uint8_t latched_mods) {
    static uint8_t previous_latched_mods = 0;
    uint8_t        new_mods = latched_mods & ~previous_latched_mods;
    previous_latched_mods   = latched_mods;
    if (new_mods)
        play_mod_on_song(new_mods);
    else
        PLAY_SONG(off_song);
}

void latched_mods_expired_keymap(void) {
    PLAY_SONG(latches_expired_song);
}

static bool layers_turned_on(layer_state_t before, layer_state_t after,
                             layer_state_t layers) {
    return (~before & after & layers) != 0;
}

static bool layers_turned_off(layer_state_t before, layer_state_t after,
                              layer_state_t layers) {
    return (before & ~after & layers) != 0;
}

// Plays the note of one of the modifiers, the first of Shift, Ctrl, Alt and
// right Alt
static void play_mod_on_song(uint8_t mods) {
    if (mods & MOD_MASK_SHIFT)
        PLAY_SONG(shift_on_song);
    else if (mods & MOD_MASK_CTRL)
        PLAY_SONG(ctrl_on_song);
    else if (mods & MOD_BIT(KC_LALT))
        PLAY_SONG(alt_on_song);
    else if (mods & MOD_BIT(KC_RALT))
        PLAY_SONG(ralt_on_song);
}
#endif
