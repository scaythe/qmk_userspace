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
// functions handle them without delaying any key to tell a tap from a hold,
// as readme.md describes.

#pragma once

#include "bwpo_keycodes.h"

bool process_latch_mods(uint16_t keycode, keyrecord_t *record);
void post_process_latch_mods(uint16_t keycode, keyrecord_t *record);
void end_expired_latched_mods(void);

// Counts the press of each held latch modifier key as a hold, so that its
// release latches nothing
void use_held_latch_mod_keys(void);

// Called with the latched modifiers each time they change. By default, it
// does nothing.
void latched_mods_changed_keymap(uint8_t latched_mods);

// Called with the latched modifiers that end after LATCH_TIMEOUT, after
// latched_mods_changed_keymap. By default, it does nothing.
void latched_mods_expired_keymap(uint8_t expired_mods);
