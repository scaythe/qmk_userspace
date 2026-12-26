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

// Layers of the bwpo keymaps, and the keys that activate them.

#pragma once

#include "bwpo_keycodes.h"

// QMK saves the base layer in the EEPROM as its bit in an 8-bit mask, so
// the base layers must be among the first eight layers. A change in the
// order of these layers can change the layer that the keyboard starts on.
enum bwpo_layers {
    _HOST,
    // Completes the Host layer, and is not a base layer
    _HOME_ROW_MODS,
    _BWPO,
    _BWPO_FOR_AZERTY,
    _BFA_SYMB,
    _QWERTY,
    _Q_SYMB,
    _NAVNUM,
    _BWPO_NAVNUM,
    _BFA_NAVNUM,
    _Q_NAVNUM,
    _FUNCTION,
    _BWPO_FUNCTION,
    _ADJUST,
};

#define LAYER_BIT(layer) ((layer_state_t)1 << (layer))

#define NAVNUM LA_LAYER(_NAVNUM)
#define FUNCTION LA_LAYER(_FUNCTION)
#define ADJUST MO(_ADJUST)
#define HOME_ROW_MODS TG(_HOME_ROW_MODS)

#define HOST DF(_HOST)
#define QWERTY DF(_QWERTY)
#define BWPO_FA DF(_BWPO_FOR_AZERTY)
#define BWPO DF(_BWPO)

#define SAVE_HO PDF(_HOST)
#define SAVE_QW PDF(_QWERTY)
#define SAVE_FA PDF(_BWPO_FOR_AZERTY)
#define SAVE_BW PDF(_BWPO)

// Called with the state of the layers that the userspace has computed, when
// this state changes. Returns the new state. By default, it changes
// nothing.
layer_state_t layer_state_set_keymap(layer_state_t state);
