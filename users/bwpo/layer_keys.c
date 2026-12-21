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

#include "layer_keys.h"

// A latched layer ends after LATCH_TIMEOUT only when LATCH_TIMEOUT is
// defined and positive
#if defined(LATCH_TIMEOUT) && LATCH_TIMEOUT > 0
#    define LATCHED_LAYER_TIMES_OUT
#endif

// Number of layer keys that can be held or latched at the same time
#define MAX_LAYER_KEYS 8

typedef struct {
    keypos_t position;
    uint8_t  layer;
    uint16_t pressed_at;
    // A tap on a latch layer key latches its layer, a tap on an MO key
    // does not
    bool latches_on_tap;
    // Released after a tap, its layer applies to the next key only
    bool latched;
    bool other_key_pressed;
    // Pressed while its layer was latched
    bool cancels_on_tap;
} layer_key_t;

// From the oldest pressed to the last pressed
static layer_key_t layer_keys[MAX_LAYER_KEYS];
static uint8_t     layer_key_count = 0;

// Layers that the layer keys turned on
static layer_state_t applied_layers = 0;

#ifdef LATCHED_LAYER_TIMES_OUT
static uint16_t latched_since;
#endif

static bool is_layer_key(uint16_t keycode);
static bool is_latch_layer_key(uint16_t keycode);
static bool is_modifier_key(uint16_t keycode);
#ifdef LATCHED_LAYER_TIMES_OUT
static layer_key_t *find_latched_layer_key(void);
#endif
static bool          process_other_key(keyrecord_t *record);
static void          press_layer_key(uint16_t keycode, keypos_t position);
static uint8_t       get_key_layer(uint16_t keycode);
static void          release_layer_key(keypos_t position);
static void          latch_layer(layer_key_t *key);
static bool          is_latched_layer(uint8_t layer);
static void          mark_other_key_pressed(void);
static void          remove_latched_layer_key(void);
static void          add_layer_key(layer_key_t key);
static layer_key_t  *find_held_layer_key(keypos_t position);
static bool          latches_layer(const layer_key_t *key);
static bool          is_layer_held_by_another_key(const layer_key_t *key);
static void          remove_layer_key(const layer_key_t *key);
static void          apply_layer_keys(void);
static layer_state_t get_layer_keys_state(void);

bool process_layer_keys(uint16_t keycode, keyrecord_t *record) {
    if (!is_layer_key(keycode)) return process_other_key(record);
    if (record->event.pressed)
        press_layer_key(keycode, record->event.key);
    else
        release_layer_key(record->event.key);
    return false;
}

// The latched layer applies to the key that QMK has just processed, and
// ends after it, unless that key is a modifier. QMK does not post-process
// the latch modifier keys, whose processing returns false.
void post_process_layer_keys(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || is_layer_key(keycode) ||
        is_modifier_key(keycode))
        return;
    remove_latched_layer_key();
    apply_layer_keys();
}

void end_expired_latched_layer(void) {
#ifdef LATCHED_LAYER_TIMES_OUT
    layer_key_t *key = find_latched_layer_key();
    if (key == NULL || timer_elapsed(latched_since) < LATCH_TIMEOUT) return;
    uint8_t layer = key->layer;
    remove_layer_key(key);
    apply_layer_keys();
    latched_layer_expired_keymap(layer);
#endif
}

__attribute__((weak)) void latched_layer_expired_keymap(uint8_t layer) {}

static bool is_layer_key(uint16_t keycode) {
    return is_latch_layer_key(keycode) || IS_QK_MOMENTARY(keycode);
}

static bool is_latch_layer_key(uint16_t keycode) {
    return keycode >= LATCH_LAYER_KEYCODES_START &&
           keycode < LATCH_LAYER_KEYCODES_END;
}

static bool is_modifier_key(uint16_t keycode) {
    return IS_MODIFIER_KEYCODE(keycode) || IS_QK_LAYER_MOD(keycode);
}

#ifdef LATCHED_LAYER_TIMES_OUT
static layer_key_t *find_latched_layer_key(void) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (layer_keys[i].latched) return &layer_keys[i];
    return NULL;
}
#endif

static bool process_other_key(keyrecord_t *record) {
    if (record->event.pressed) mark_other_key_pressed();
    return true;
}

static void press_layer_key(uint16_t keycode, keypos_t position) {
    uint8_t     layer = get_key_layer(keycode);
    layer_key_t key   = {
        .position       = position,
        .layer          = layer,
        .pressed_at     = timer_read(),
        .latches_on_tap = is_latch_layer_key(keycode),
        .cancels_on_tap = is_latched_layer(layer),
    };
    mark_other_key_pressed();
    remove_latched_layer_key();
    add_layer_key(key);
    apply_layer_keys();
}

static uint8_t get_key_layer(uint16_t keycode) {
    if (is_latch_layer_key(keycode))
        return keycode - LATCH_LAYER_KEYCODES_START;
    return QK_MOMENTARY_GET_LAYER(keycode);
}

static void release_layer_key(keypos_t position) {
    layer_key_t *key = find_held_layer_key(position);
    if (key == NULL) return;
    if (latches_layer(key))
        latch_layer(key);
    else
        remove_layer_key(key);
    apply_layer_keys();
}

static void latch_layer(layer_key_t *key) {
    key->latched = true;
#ifdef LATCHED_LAYER_TIMES_OUT
    latched_since = timer_read();
#endif
}

static bool is_latched_layer(uint8_t layer) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (layer_keys[i].latched && layer_keys[i].layer == layer)
            return true;
    return false;
}

static void mark_other_key_pressed(void) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        layer_keys[i].other_key_pressed = true;
}

static void remove_latched_layer_key(void) {
    for (uint8_t i = layer_key_count; i > 0; i--)
        if (layer_keys[i - 1].latched) remove_layer_key(&layer_keys[i - 1]);
}

// When MAX_LAYER_KEYS layer keys are already held or latched, the key does
// nothing
static void add_layer_key(layer_key_t key) {
    if (layer_key_count == MAX_LAYER_KEYS) return;
    layer_keys[layer_key_count++] = key;
}

static layer_key_t *find_held_layer_key(keypos_t position) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (!layer_keys[i].latched &&
            KEYEQ(layer_keys[i].position, position))
            return &layer_keys[i];
    return NULL;
}

// A tap is a press shorter than TAPPING_TERM during which no other key was
// pressed. A tap on the key of a latched layer cancels that layer. A tap on
// a key whose layer another held key applies does nothing.
static bool latches_layer(const layer_key_t *key) {
    return key->latches_on_tap && !key->other_key_pressed &&
           timer_elapsed(key->pressed_at) < TAPPING_TERM &&
           !key->cancels_on_tap && !is_layer_held_by_another_key(key);
}

static bool is_layer_held_by_another_key(const layer_key_t *key) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (&layer_keys[i] != key && !layer_keys[i].latched &&
            layer_keys[i].layer == key->layer)
            return true;
    return false;
}

static void remove_layer_key(const layer_key_t *key) {
    uint8_t index = key - layer_keys;
    for (uint8_t i = index; i + 1 < layer_key_count; i++)
        layer_keys[i] = layer_keys[i + 1];
    layer_key_count--;
}

static void apply_layer_keys(void) {
    layer_state_t layers = get_layer_keys_state();
    if (layers == applied_layers) return;
    layer_state_set((layer_state & ~applied_layers) | layers);
    applied_layers = layers;
}

#ifdef LAST_LAYER_KEY_WINS
// Only the layer of the last pressed layer key applies, even when the layer
// of an older key comes after it in the keymap
static layer_state_t get_layer_keys_state(void) {
    if (layer_key_count == 0) return 0;
    return (layer_state_t)1 << layer_keys[layer_key_count - 1].layer;
}
#else
// The layers of all the layer keys apply, and QMK gives precedence to the
// one that comes last in the keymap
static layer_state_t get_layer_keys_state(void) {
    layer_state_t layers = 0;
    for (uint8_t i = 0; i < layer_key_count; i++)
        layers |= (layer_state_t)1 << layer_keys[i].layer;
    return layers;
}
#endif
