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
#include "bwpo_keycodes.h"
#include "layer_keys.h"
#include "oneshot_mods.h"

// The EEPROM holds the number of the saved base layer, so a change in the
// order of these layers can change the layer that the keyboard starts on
enum preonic_layers {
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

// A Raise key pressed again while NavNum is pending activates the Function
// layer, and a third press returns to the base layer.
#define RAISE OSH_LAYER(_NAVNUM)
#define FUNCTION OSH_LAYER(_FUNCTION)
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
 * ,-----------------------------------------------------------------------------------.
 * | Esc  |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  | F13  |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  | Menu |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * | Bksp |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |Delete|
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |Shift |   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  |Shift |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * | Ctrl | GUI  | LAlt |Raise | RAlt |Space |Enter | RAlt |Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_HOST] = LAYOUT_preonic_grid( \
  KC_ESC,   KC_1,    KC_2,     KC_3,  KC_4,     KC_5,   KC_6,   KC_7,     KC_8,    KC_9,     KC_0,    KC_F13,   \
  KC_TAB,   KC_Q,    KC_W,     KC_E,  KC_R,     KC_T,   KC_Y,   KC_U,     KC_I,    KC_O,     KC_P,    KC_APP,   \
  KC_BSPC,  KC_A,    KC_S,     KC_D,  KC_F,     KC_G,   KC_H,   KC_J,     KC_K,    KC_L,     KC_SCLN, KC_DEL,   \
  OSH_LSFT, KC_Z,    KC_X,     KC_C,  KC_V,     KC_B,   KC_N,   KC_M,     KC_COMM, KC_DOT,   KC_SLSH, OSH_RSFT, \
  OSH_LCTL, KC_LGUI, OSH_LALT, RAISE, OSH_RALT, KC_SPC, KC_ENT, OSH_RALT, RAISE,   OSH_LALT, KC_RGUI, OSH_RCTL  \
),

/* bwpo
 * The keys of the host layer, for a host that uses the bwpo(ortho) xkb layout.
 * With this base layer, the bwpo function layer completes the Function layer.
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
 * | Ctrl | GUI  | LAlt |Raise |Symbol|Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_BWPO_FOR_AZERTY] = LAYOUT_preonic_grid( \
  _______, S(KC_1), S(KC_2), S(KC_3), S(KC_4),              S(KC_5), S(KC_6), S(KC_7),              S(KC_8), S(KC_9), S(KC_0), _______, \
  _______, KC_B,    KC_Z,    KC_P,    KC_O,                 KC_W,    KC_SCLN, KC_V,                 KC_D,    KC_L,    KC_J,    _______, \
  _______, KC_Q,    KC_U,    KC_I,    KC_E,                 KC_M,    KC_C,    KC_T,                 KC_S,    KC_R,    KC_N,    _______, \
  _______, KC_3,    KC_Y,    KC_X,    S(KC_COMM),           KC_K,    KC_4,    KC_A,                 KC_G,    KC_H,    KC_F,    _______, \
  _______, _______, _______, _______, OSH_LAYER(_BFA_SYMB), _______, _______, OSH_LAYER(_BFA_SYMB), _______, _______, _______, _______  \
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
 * | Ctrl | GUI  | LAlt |Raise |Symbol|Space |Enter |Symbol|Raise | LAlt | GUI  | Ctrl |
 * `-----------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______,            _______, _______, _______,            _______, _______, _______, KC_GRV,  \
  _______, _______, _______, _______, _______,            _______, _______, _______,            _______, _______, _______, _______, \
  _______, _______, _______, _______, _______,            _______, _______, _______,            _______, _______, _______, _______, \
  _______, _______, _______, _______, _______,            _______, _______, _______,            _______, _______, _______, _______, \
  _______, _______, _______, _______, OSH_LAYER(_Q_SYMB), _______, _______, OSH_LAYER(_Q_SYMB), _______, _______, _______, _______  \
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
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  Esc | Home |  Up  |  End | PgUp |NumLck|   7  |   8  |   9  |   /  |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |SelAll| Left | Down |Right | PgDn |   -  |   4  |   5  |   6  |   0  |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      | Undo |  Cut | Copy |Paste | Redo |   ,  |   1  |   2  |   3  |   .  |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      | Func |      |      |      |      | Func |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_NAVNUM] = LAYOUT_preonic_grid( \
  _______, _______,    _______, _______,  _______, _______, _______, _______, _______,  _______, _______, _______, \
  _______, KC_ESC,     KC_HOME, KC_UP,    KC_END,  KC_PGUP, KC_NUM,  KC_KP_7, KC_KP_8,  KC_KP_9, KC_PSLS, _______, \
  _______, SELECT_ALL, KC_LEFT, KC_DOWN,  KC_RGHT, KC_PGDN, KC_PMNS, KC_KP_4, KC_KP_5,  KC_KP_6, KC_KP_0, _______, \
  _______, KC_UNDO,    KC_CUT,  KC_COPY,  KC_PSTE, KC_AGIN, KC_PCMM, KC_KP_1, KC_KP_2,  KC_KP_3, KC_PDOT, _______, \
  _______, _______,    _______, FUNCTION, _______, _______, _______, _______, FUNCTION, _______, _______, _______  \
),

/* Function (Raise twice)
 * ,-----------------------------------------------------------------------------------.
 * |      |      |      |      |      |      |      |      |      |      |      |Adjust|
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |  F1  |  F2  |  F3  |  F4  | Lock |PrtScr| XXXX | XXXX | XXXX |ScrLck|      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |  F5  |  F6  |  F7  |  F8  | Play |Insert| XXXX | XXXX | XXXX | XXXX |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |  F9  |  F10 |  F11 |  F12 |  F13 | XXXX | XXXX | XXXX | XXXX | XXXX |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      | XXXX |      |      |      |      | XXXX |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
[_FUNCTION] = LAYOUT_preonic_grid( \
  _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, ADJUST,  \
  _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   LOCK_SCREEN, KC_PSCR, XXXXXXX, XXXXXXX, XXXXXXX, KC_SCRL, _______, \
  _______, KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_MPLY,     KC_INS,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, \
  _______, KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_F13,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, \
  _______, _______, _______, XXXXXXX, _______, _______,     _______, _______, XXXXXXX, _______, _______, _______  \
),

/* bwpo function
 * Completes the Function layer on the bwpo base layer. The accented letters are
 * on US keys that the grid lacks, where the bwpo(ortho) xkb layout puts them.
 * Undo, Cut, Copy and Paste send Ctrl with the keys of z, x, c and v in this
 * layout, and Redo sends Ctrl and Shift with the key of z.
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
  _______, _______, _______, _______, _______, _______, _______,          _______,    _______,    _______,    _______,    _______, \
  _______, _______, _______, _______, _______, _______, _______,          KC_BSLS,    _______,    KC_QUOT,    _______,    _______, \
  _______, _______, _______, _______, _______, _______, _______,          KC_RBRC,    KC_LBRC,    KC_EQL,     KC_MINS,    _______, \
  _______, _______, _______, _______, _______, _______, LCTL(LSFT(KC_T)), LCTL(KC_U), LCTL(KC_H), LCTL(KC_C), LCTL(KC_T), _______, \
  _______, _______, _______, _______, _______, _______, _______,          _______,    _______,    _______,    _______,    _______  \
),

/* Adjust (Raise twice, then the top right key held)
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
#ifdef AUDIO_ENABLE
static void play_layer_song(layer_state_t state);
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
    state = apply_bwpo_layer(state, _FUNCTION, _BWPO_FUNCTION);
#ifdef AUDIO_ENABLE
    play_layer_song(state);
#endif
    return state;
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

#ifdef AUDIO_ENABLE
// Plays a note when a NavNum, Function, Adjust or symbol layer is
// activated, or when a one-shot modifier starts waiting, and a low note
// when it ends. When a pending layer or a waiting modifier expires, its
// note is followed by the same note an octave lower.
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

static float navnum_expired_song[][2]   = SONG(S__NOTE(_C4), S__NOTE(_C3));
static float shift_expired_song[][2]    = SONG(S__NOTE(_D4), S__NOTE(_D3));
static float symbols_expired_song[][2]  = SONG(S__NOTE(_E4), S__NOTE(_E3));
static float ctrl_expired_song[][2]     = SONG(S__NOTE(_F4), S__NOTE(_F3));
static float function_expired_song[][2] = SONG(S__NOTE(_G4), S__NOTE(_G3));
static float alt_expired_song[][2]      = SONG(S__NOTE(_A4), S__NOTE(_A3));
static float ralt_expired_song[][2]     = SONG(S__NOTE(_B4), S__NOTE(_B3));

static bool layers_turned_on(layer_state_t before, layer_state_t after,
                             layer_state_t layers);
static bool layers_turned_off(layer_state_t before, layer_state_t after,
                              layer_state_t layers);
static void play_mod_on_song(uint8_t mods);
static void play_mod_expired_song(uint8_t mods);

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

void pending_layer_expired_keymap(uint8_t layer) {
    if (layer == _NAVNUM)
        PLAY_SONG(navnum_expired_song);
    else if (layer == _FUNCTION)
        PLAY_SONG(function_expired_song);
    else if (LAYER_BIT(layer) & SYMBOL_LAYERS)
        PLAY_SONG(symbols_expired_song);
}

// A modifier that starts waiting plays its note, and the end of a wait
// plays the low note
void oneshot_mods_changed_keymap(uint8_t waiting_mods) {
    static uint8_t previous_waiting_mods = 0;
    uint8_t        new_mods = waiting_mods & ~previous_waiting_mods;
    previous_waiting_mods   = waiting_mods;
    if (new_mods)
        play_mod_on_song(new_mods);
    else
        PLAY_SONG(off_song);
}

void oneshot_mods_expired_keymap(uint8_t expired_mods) {
    play_mod_expired_song(expired_mods);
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

static void play_mod_expired_song(uint8_t mods) {
    if (mods & MOD_MASK_SHIFT)
        PLAY_SONG(shift_expired_song);
    else if (mods & MOD_MASK_CTRL)
        PLAY_SONG(ctrl_expired_song);
    else if (mods & MOD_BIT(KC_LALT))
        PLAY_SONG(alt_expired_song);
    else if (mods & MOD_BIT(KC_RALT))
        PLAY_SONG(ralt_expired_song);
}
#endif
