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

// Consumer keys send a usage of the Consumer page, which does not depend on the
// keyboard layout of the host. QMK has no keycode for these usages.

#pragma once

#include QMK_KEYBOARD_H

enum consumer_keycodes {
    // First keycode of the consumer keys
    CONSUMER_KEYCODES_START = SAFE_RANGE,
    // AL Terminal Lock/Screensaver
    LOCK_SCREEN = CONSUMER_KEYCODES_START,
    // AC Select All
    SELECT_ALL,
    // First keycode after the consumer keys
    CONSUMER_KEYCODES_END,
};

bool process_consumer_keys(uint16_t keycode, keyrecord_t *record);
