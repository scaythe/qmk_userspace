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

#pragma once

// Delay in milliseconds after the last latch, after which all the latches
// end if no action key is pressed
#define LATCH_TIMEOUT 3000

// Delay in milliseconds after which a held home row mod is a modifier, long
// enough for a key of a word typed fast to stay a tap
#define HOME_ROW_MOD_TAPPING_TERM 300
#define TAPPING_TERM_PER_KEY

// Delay in milliseconds after the press of a key that is_flow_tap_key of
// QMK accepts, during which the home row mods on such keys send their
// character on their press
#define FLOW_TAP_TERM 150
