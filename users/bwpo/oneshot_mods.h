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

// One-shot modifier keys are the OSH_* keys of bwpo_keycodes.h. These
// functions handle them without delaying any key to tell a tap from a hold,
// as readme.md describes.

#pragma once

#include "bwpo_keycodes.h"

bool is_oneshot_mod_key(uint16_t keycode);
bool process_oneshot_mods(uint16_t keycode, keyrecord_t *record);
void post_process_oneshot_mods(uint16_t keycode, keyrecord_t *record);
void end_expired_oneshot_mods(void);

// Called with the waiting one-shot modifiers each time they change. By
// default, it does nothing.
void oneshot_mods_changed_keymap(uint8_t waiting_mods);

// Called with the waiting one-shot modifiers that are released after
// ONESHOT_TIMEOUT, after oneshot_mods_changed_keymap. By default, it does
// nothing.
void oneshot_mods_expired_keymap(uint8_t expired_mods);
