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

// Keycodes of the bwpo userspace.

#pragma once

#include QMK_KEYBOARD_H

enum bwpo_keycodes {
    // Consumer keys, as consumer_keys.h describes
    CONSUMER_KEYCODES_START = SAFE_RANGE,
    // AL Terminal Lock/Screensaver
    LOCK_SCREEN = CONSUMER_KEYCODES_START,
    // AC Select All
    SELECT_ALL,
    // First keycode after the consumer keys
    CONSUMER_KEYCODES_END,

    // Locks the layers of the layer keys, as layer_keys.h describes
    LAYER_LOCK = CONSUMER_KEYCODES_END,
};

// While QMK waits to tell a tap from a hold on a mod-tap key, it processes
// at once the release of a key pressed before it, unless this key is a
// modifier or an MO key. The mod-tap key would then miss the modifier or
// the layer. The latch keys therefore use keycodes that QMK recognizes as
// such keys, and that no other key uses.

// Latch modifier keys, as latch_mods.h describes: a modifier without a key
#define LA_LSFT LSFT(KC_NO)
#define LA_RSFT RSFT(KC_NO)
#define LA_LCTL LCTL(KC_NO)
#define LA_RCTL RCTL(KC_NO)
#define LA_LALT LALT(KC_NO)
#define LA_RALT RALT(KC_NO)

// Latch layer key of a layer, as layer_keys.h describes: an MO key of a
// layer above the last one
#define LA_LAYER(layer) MO(MAX_LAYER + (layer))

static inline bool is_latch_mod_key(uint16_t keycode) {
    return IS_QK_MODS(keycode) &&
           QK_MODS_GET_BASIC_KEYCODE(keycode) == KC_NO;
}

static inline bool is_layer_key(uint16_t keycode);

static inline bool is_latch_layer_key(uint16_t keycode) {
    return is_layer_key(keycode) &&
           QK_MOMENTARY_GET_LAYER(keycode) >= MAX_LAYER;
}

// The latch layer keys and the MO keys of the keymaps
static inline bool is_layer_key(uint16_t keycode) {
    return IS_QK_MOMENTARY(keycode);
}
