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

static bool is_tap(const key_press_t *press);

void start_key_press(key_press_t *press, bool ends_latch) {
    press->pressed_at        = timer_read();
    press->other_key_pressed = false;
    press->ended_latch       = ends_latch;
}

void set_other_key_pressed(key_press_t *press) {
    press->other_key_pressed = true;
}

// A press that ended a latch cannot start a new one
bool is_latching(const key_press_t *press) {
    return is_tap(press) && !press->ended_latch;
}

void start_latch(latch_t *latch) {
    latch->latched       = true;
    latch->latched_since = timer_read();
}

void end_latch(latch_t *latch) {
    latch->latched = false;
}

bool is_latch_expired(const latch_t *latch) {
#if defined(LATCH_TIMEOUT) && LATCH_TIMEOUT > 0
    return latch->latched &&
           timer_elapsed(latch->latched_since) >= LATCH_TIMEOUT;
#else
    return false;
#endif
}

// A tap is a press shorter than TAPPING_TERM during which no other key was
// pressed
static bool is_tap(const key_press_t *press) {
    return !press->other_key_pressed &&
           timer_elapsed(press->pressed_at) < TAPPING_TERM;
}
