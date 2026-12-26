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

// Keycodes of the bwpo userspace. Each group of keys has its own range, so
// that the code that handles a group recognizes its keys by their range.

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

    // Latch modifier keys, as latch_mods.h describes
    LATCH_MOD_KEYCODES_START = CONSUMER_KEYCODES_END,
    LA_LSFT                  = LATCH_MOD_KEYCODES_START,
    LA_RSFT,
    LA_LCTL,
    LA_RCTL,
    LA_LALT,
    LA_RALT,
    // First keycode after the latch modifier keys
    LATCH_MOD_KEYCODES_END,

    // Latch layer keys, one for each layer, as layer_keys.h describes
    LATCH_LAYER_KEYCODES_START = LATCH_MOD_KEYCODES_END,
    // First keycode after the latch layer keys
    LATCH_LAYER_KEYCODES_END = LATCH_LAYER_KEYCODES_START + MAX_LAYER,

    // Locks the layers of the layer keys, as layer_keys.h describes
    LAYER_LOCK = LATCH_LAYER_KEYCODES_END,
};

// The latch layer key of a layer
#define LA_LAYER(layer) (LATCH_LAYER_KEYCODES_START + (layer))

static inline bool is_latch_mod_key(uint16_t keycode) {
    return keycode >= LATCH_MOD_KEYCODES_START &&
           keycode < LATCH_MOD_KEYCODES_END;
}

static inline bool is_latch_layer_key(uint16_t keycode) {
    return keycode >= LATCH_LAYER_KEYCODES_START &&
           keycode < LATCH_LAYER_KEYCODES_END;
}

// The latch layer keys and the MO keys of the keymaps
static inline bool is_layer_key(uint16_t keycode) {
    return is_latch_layer_key(keycode) || IS_QK_MOMENTARY(keycode);
}
