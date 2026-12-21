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

#include "caps_lock.h"
#include "latch_mods.h"

static bool toggles_caps_lock(uint16_t keycode);

// The press of the Shift key also cancels the latching of the held latch
// modifier keys, so that it latches no Shift
void process_caps_lock(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || !toggles_caps_lock(keycode)) return;
    tap_code(KC_CAPS);
    cancel_held_latch_mods_latching();
}

// A Shift key pressed while Caps Lock is on, or while the host sees the
// other Shift key held, toggles Caps Lock. The host reports the state of
// Caps Lock through the keyboard LEDs.
static bool toggles_caps_lock(uint16_t keycode) {
    if (keycode != LA_LSFT && keycode != LA_RSFT) return false;
    if (host_keyboard_led_state().caps_lock) return true;
    uint8_t other_shift =
        keycode == LA_LSFT ? MOD_BIT(KC_RSFT) : MOD_BIT(KC_LSFT);
    return (get_mods() & other_shift) != 0;
}
