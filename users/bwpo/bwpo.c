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

#include "bwpo_layers.h"
#include "caps_lock.h"
#include "consumer_keys.h"
#include "layer_keys.h"
#include "latch_mods.h"

// Processes the keycodes of the keymap. By default, it lets every key
// through.
__attribute__((weak)) bool process_record_keymap(uint16_t     keycode,
                                                 keyrecord_t *record) {
    return true;
}

// The layer keys see every key, those of the keymap included, to know when
// a press cancels the latching of the held layer keys. The latch modifiers
// see every key but the layer keys, to know when a held or latched modifier
// is used. Caps Lock sees every key, after the latch modifiers.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    bool continues = process_layer_keys(keycode, record) &&
                     process_latch_mods(keycode, record) &&
                     process_record_keymap(keycode, record) &&
                     process_consumer_keys(keycode, record);
    process_caps_lock(keycode, record);
    return continues;
}

static void end_used_latches(void);

// The latches apply to the action key that QMK has just processed, and end
// after it
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    end_used_latches();
}

// QMK does not post-process a key that one of its process functions
// handles, such as the trigger of a key override, so the latches that this
// key used end here
void housekeeping_task_user(void) {
    end_used_latches();
    end_expired_latched_layers();
    end_expired_latched_mods();
}

static void end_used_latches(void) {
    end_used_latched_layers();
    end_used_latched_mods();
}

__attribute__((weak)) layer_state_t
layer_state_set_keymap(layer_state_t state) {
    return state;
}

static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer,
                                      uint8_t bwpo_layer);

layer_state_t layer_state_set_user(layer_state_t state) {
    return layer_state_set_keymap(
        apply_bwpo_layer(state, _FUNCTION, _BWPO_FUNCTION));
}

// On the bwpo base layer, a bwpo layer applies together with the layer that
// it completes
static layer_state_t apply_bwpo_layer(layer_state_t state, uint8_t layer,
                                      uint8_t bwpo_layer) {
    if (get_highest_layer(default_layer_state) == _BWPO &&
        layer_state_cmp(state, layer))
        return state | LAYER_BIT(bwpo_layer);
    return state & ~LAYER_BIT(bwpo_layer);
}
