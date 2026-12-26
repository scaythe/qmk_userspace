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

// The two mechanisms of a latch key, as readme.md describes: the latching
// of a press of the key, which tells whether its release starts a latch,
// and the latch itself.

#pragma once

#include "bwpo_keycodes.h"
#include "tapping.h"

typedef struct {
    tapping_t tapping;
    // The press ended the latch of the layer or the modifier of the key
    bool ended_latch;
} latching_t;

typedef struct {
    bool latched;
    // The layer or the modifier applies to an action key that QMK is
    // processing or has processed
    bool used;
} latch_t;

// Called on the press of the key. The caller ends the latch that the press
// ends.
void start_latching(latching_t *latching, bool ends_latch);
void cancel_latching(latching_t *latching);
// Whether the release of the press starts a latch
bool is_latching(const latching_t *latching);

// Also restarts the delay of all the other latches, so that they all expire
// together
void start_latch(latch_t *latch);
// Called on the press of an action key, while the latch is started
void use_latch(latch_t *latch);
void end_latch(latch_t *latch);
// Always false when LATCH_TIMEOUT is 0
bool is_latch_expired(const latch_t *latch);

// Modifier keys change what the next keys do: the regular modifiers, the
// latch modifier keys, the layer keys, LAYER_LOCK and the held mod-tap
// keys. All the other keys are action keys, tapped mod-tap keys included.
bool is_action_key_press(uint16_t keycode, const keyrecord_t *record);
