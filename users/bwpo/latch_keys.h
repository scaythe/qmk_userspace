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

// The two mechanisms of a latch key, as readme.md describes: the press of
// the key, which tells a tap from a hold, and the latch that a tap starts.

#pragma once

#include QMK_KEYBOARD_H

typedef struct {
    uint16_t pressed_at;
    bool     other_key_pressed;
    // The press ended the latch of the layer or the modifier of the key
    bool ended_latch;
} key_press_t;

typedef struct {
    bool     latched;
    uint16_t latched_since;
} latch_t;

// The caller ends the latch that the press ends
void start_key_press(key_press_t *press, bool ends_latch);
void set_other_key_pressed(key_press_t *press);
// Whether the release of the press starts a latch
bool is_latching(const key_press_t *press);

void start_latch(latch_t *latch);
void end_latch(latch_t *latch);
// Always false when LATCH_TIMEOUT is not defined or not positive
bool is_latch_expired(const latch_t *latch);
