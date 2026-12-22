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

#include "tapping.h"

void start_tapping(tapping_t *tapping) {
    tapping->pressed_at = timer_read32();
    tapping->cancelled  = false;
}

void cancel_tapping(tapping_t *tapping) {
    tapping->cancelled = true;
}

// A tap is a press shorter than TAPPING_TERM that nothing cancelled
bool is_tap(const tapping_t *tapping) {
    return !tapping->cancelled &&
           timer_elapsed32(tapping->pressed_at) < TAPPING_TERM;
}
