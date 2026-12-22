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

// Latch modifier keys are the LA_* keys of bwpo_keycodes.h. These
// functions handle them without delaying any key, as readme.md describes.

#pragma once

#include "bwpo_keycodes.h"

bool process_latch_mods(uint16_t keycode, keyrecord_t *record);
// Ends the latched modifiers that applied to an action key
void end_used_latched_mods(void);
void end_expired_latched_mods(void);

// Cancels the latching of each held latch modifier key, so that its
// release latches nothing
void cancel_held_latch_mods_latching(void);

// Called with the latched modifiers each time they change. By default, it
// does nothing.
void latched_mods_changed_keymap(uint8_t latched_mods);

// Called when the latched modifiers end after LATCH_TIMEOUT, after
// latched_mods_changed_keymap. By default, it does nothing.
void latched_mods_expired_keymap(void);
