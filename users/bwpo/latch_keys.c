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

#include "latch_keys.h"

static uint16_t last_latch_started_at;

void start_latching(latching_t *latching, bool ends_latch) {
    start_tapping(&latching->tapping);
    latching->ended_latch = ends_latch;
}

void cancel_latching(latching_t *latching) {
    cancel_tapping(&latching->tapping);
}

// A tap starts a latch, unless its press ended one
bool is_latching(const latching_t *latching) {
    return is_tap(&latching->tapping) && !latching->ended_latch;
}

void start_latch(latch_t *latch) {
    latch->latched        = true;
    latch->used           = false;
    last_latch_started_at = timer_read();
}

void use_latch(latch_t *latch) {
    latch->used = true;
}

void end_latch(latch_t *latch) {
    latch->latched = false;
    latch->used    = false;
}

bool is_latch_expired(const latch_t *latch) {
#if defined(LATCH_TIMEOUT) && LATCH_TIMEOUT > 0
    return latch->latched &&
           timer_elapsed(last_latch_started_at) >= LATCH_TIMEOUT;
#else
    return false;
#endif
}

bool is_action_key(uint16_t keycode) {
    return !IS_MODIFIER_KEYCODE(keycode) && !is_latch_mod_key(keycode) &&
           !is_layer_key(keycode);
}
