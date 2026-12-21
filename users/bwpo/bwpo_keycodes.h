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

    // One-shot modifier keys, as oneshot_mods.h describes
    ONESHOT_MOD_KEYCODES_START = CONSUMER_KEYCODES_END,
    OSH_LSFT                   = ONESHOT_MOD_KEYCODES_START,
    OSH_RSFT,
    OSH_LCTL,
    OSH_RCTL,
    OSH_LALT,
    OSH_RALT,
    // First keycode after the one-shot modifier keys
    ONESHOT_MOD_KEYCODES_END,

    // One-shot layer keys, one for each layer, as layer_keys.h describes
    ONESHOT_LAYER_KEYCODES_START = ONESHOT_MOD_KEYCODES_END,
    // First keycode after the one-shot layer keys
    ONESHOT_LAYER_KEYCODES_END = ONESHOT_LAYER_KEYCODES_START + MAX_LAYER,
};

// The one-shot layer key of a layer
#define OSH_LAYER(layer) (ONESHOT_LAYER_KEYCODES_START + (layer))
