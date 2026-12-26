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

// Layer keys are the LA_LAYER keys of bwpo_keycodes.h and the MO keys of
// the keymap, and LAYER_LOCK locks their layers. These functions handle
// them in place of QMK, as readme.md describes.

#pragma once

#include "bwpo_keycodes.h"

bool process_layer_keys(uint16_t keycode, keyrecord_t *record);
// Ends the latched layers that applied to an action key
void end_used_latched_layers(void);
void end_expired_latched_layers(void);

// Called when the latched layers end after LATCH_TIMEOUT. By default, it
// does nothing.
void latched_layers_expired_keymap(void);

// Called when LAYER_LOCK locks layers. By default, it does nothing.
void layers_locked_keymap(void);
