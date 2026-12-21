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

#include "consumer_keys.h"

// Consumer usage that reports no consumer key pressed
#define NO_CONSUMER_USAGE 0

// The usage of each consumer key, at the index of its keycode from
// CONSUMER_KEYCODES_START
static const uint16_t consumer_usages[] = {
    [LOCK_SCREEN - CONSUMER_KEYCODES_START] = AL_LOCK,
    [SELECT_ALL - CONSUMER_KEYCODES_START]  = AC_SELECT_ALL,
};

_Static_assert(
    ARRAY_SIZE(consumer_usages) ==
        CONSUMER_KEYCODES_END - CONSUMER_KEYCODES_START,
    "consumer_usages must give the usage of the last consumer key");

static bool is_consumer_key(uint16_t keycode);

bool process_consumer_keys(uint16_t keycode, keyrecord_t *record) {
    if (!is_consumer_key(keycode)) return true;

    if (record->event.pressed)
        host_consumer_send(
            consumer_usages[keycode - CONSUMER_KEYCODES_START]);
    else
        host_consumer_send(NO_CONSUMER_USAGE);
    // QMK has no action for these keycodes, so true only lets QMK
    // post-process them like the other keys
    return true;
}

static bool is_consumer_key(uint16_t keycode) {
    return keycode >= CONSUMER_KEYCODES_START &&
           keycode < CONSUMER_KEYCODES_END;
}
