/* This program is free software: you can redistribute it and/or modify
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

// QMK reads the size of key_overrides when it compiles the keymap, so
// rules.mk gives this file as INTROSPECTION_KEYMAP_C, and not in SRC.

#include "bwpo_layers.h"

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
