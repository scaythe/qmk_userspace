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
#include "latch_keys.h"

_Static_assert(QK_MOMENTARY + 2 * MAX_LAYER - 1 <= QK_MOMENTARY_MAX,
               "The MO keycodes must hold the latch layer keys");

// Number of layer keys that can be held or latched at the same time
#define MAX_LAYER_KEYS 8

typedef struct {
    keypos_t   position;
    uint8_t    layer;
    latching_t latching;
    // A latch layer key can latch its layer, an MO key cannot
    bool can_latch;
    // Started on the release of a latching press: the layer then applies
    // to the next key only
    latch_t latch;
} layer_key_t;

// From the oldest pressed to the last pressed
static layer_key_t layer_keys[MAX_LAYER_KEYS];
static uint8_t     layer_key_count = 0;

// Layers that the layer keys turned on
static layer_state_t applied_layers = 0;

// Layers that stay on without a layer key, until the lock ends
static layer_state_t locked_layers = 0;

static void         press_layer_lock_key(void);
static void         lock_layers(void);
static layer_key_t *find_latched_layer_key(void);
static bool    process_other_key(uint16_t keycode, keyrecord_t *record);
static void    press_layer_key(uint16_t keycode, keypos_t position);
static uint8_t get_key_layer(uint16_t keycode);
static void    release_layer_key(keypos_t position);
static bool    is_latched_or_locked_layer(uint8_t layer);
static bool    is_latched_layer(uint8_t layer);
static void    use_layer_keys(void);
static void    use_layer_key(layer_key_t *key);
static void    remove_latched_layer_keys(void);
static void    add_layer_key(layer_key_t key);
static layer_key_t  *find_held_layer_key(keypos_t position);
static bool          latches_layer(const layer_key_t *key);
static bool          is_layer_held_by_another_key(const layer_key_t *key);
static void          remove_layer_key(const layer_key_t *key);
static void          apply_layer_keys(void);
static layer_state_t get_layer_keys_state(void);

bool process_layer_keys(uint16_t keycode, keyrecord_t *record) {
    if (keycode == LAYER_LOCK) {
        if (record->event.pressed) press_layer_lock_key();
        return false;
    }
    if (!is_layer_key(keycode)) return process_other_key(keycode, record);
    if (record->event.pressed)
        press_layer_key(keycode, record->event.key);
    else
        release_layer_key(record->event.key);
    return false;
}

static void press_layer_lock_key(void) {
    if (locked_layers == 0)
        lock_layers();
    else
        locked_layers = 0;
    apply_layer_keys();
}

// The lock replaces the latches, and the layer keys still held start none
// on their release
static void lock_layers(void) {
    locked_layers = get_layer_keys_state();
    use_layer_keys();
    remove_latched_layer_keys();
    layers_locked_keymap();
}

__attribute__((weak)) void layers_locked_keymap(void) {}

// An action key uses all the latched layers together
void end_used_latched_layers(void) {
    layer_key_t *key = find_latched_layer_key();
    if (key == NULL || !key->latch.used) return;
    remove_latched_layer_keys();
    apply_layer_keys();
}

void end_expired_latched_layers(void) {
    layer_key_t *key = find_latched_layer_key();
    if (key == NULL || !is_latch_expired(&key->latch)) return;
    remove_latched_layer_keys();
    apply_layer_keys();
    latched_layers_expired_keymap();
}

__attribute__((weak)) void latched_layers_expired_keymap(void) {}

static layer_key_t *find_latched_layer_key(void) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (layer_keys[i].latch.latched) return &layer_keys[i];
    return NULL;
}

static bool process_other_key(uint16_t keycode, keyrecord_t *record) {
    if (is_action_key_press(keycode, record)) use_layer_keys();
    return true;
}

static void press_layer_key(uint16_t keycode, keypos_t position) {
    uint8_t     layer = get_key_layer(keycode);
    layer_key_t key   = {
        .position  = position,
        .layer     = layer,
        .can_latch = is_latch_layer_key(keycode),
    };
    start_latching(&key.latching, is_latched_or_locked_layer(layer));
    remove_latched_layer_keys();
    locked_layers = 0;
    add_layer_key(key);
    apply_layer_keys();
}

static uint8_t get_key_layer(uint16_t keycode) {
    return QK_MOMENTARY_GET_LAYER(keycode) % MAX_LAYER;
}

static void release_layer_key(keypos_t position) {
    layer_key_t *key = find_held_layer_key(position);
    if (key == NULL) return;
    if (latches_layer(key))
        start_latch(&key->latch);
    else
        remove_layer_key(key);
    apply_layer_keys();
}

static bool is_latched_or_locked_layer(uint8_t layer) {
    return is_latched_layer(layer) ||
           (locked_layers & (layer_state_t)1 << layer) != 0;
}

static bool is_latched_layer(uint8_t layer) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (layer_keys[i].latch.latched && layer_keys[i].layer == layer)
            return true;
    return false;
}

static void use_layer_keys(void) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        use_layer_key(&layer_keys[i]);
}

static void use_layer_key(layer_key_t *key) {
    if (key->latch.latched)
        use_latch(&key->latch);
    else
        cancel_latching(&key->latching);
}

static void remove_latched_layer_keys(void) {
    for (uint8_t i = layer_key_count; i > 0; i--)
        if (layer_keys[i - 1].latch.latched)
            remove_layer_key(&layer_keys[i - 1]);
}

// When MAX_LAYER_KEYS layer keys are already held or latched, the key does
// nothing
static void add_layer_key(layer_key_t key) {
    if (layer_key_count == MAX_LAYER_KEYS) return;
    layer_keys[layer_key_count++] = key;
}

static layer_key_t *find_held_layer_key(keypos_t position) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (!layer_keys[i].latch.latched &&
            KEYEQ(layer_keys[i].position, position))
            return &layer_keys[i];
    return NULL;
}

// A key whose layer another held key applies latches nothing
static bool latches_layer(const layer_key_t *key) {
    return key->can_latch && is_latching(&key->latching) &&
           !is_layer_held_by_another_key(key);
}

static bool is_layer_held_by_another_key(const layer_key_t *key) {
    for (uint8_t i = 0; i < layer_key_count; i++)
        if (&layer_keys[i] != key && !layer_keys[i].latch.latched &&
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
    layer_state_t layers = get_layer_keys_state() | locked_layers;
    if (layers == applied_layers) return;
    layer_state_set((layer_state & ~applied_layers) | layers);
    applied_layers = layers;
}

// The layers of all the layer keys apply, and QMK gives precedence to the
// one that comes last in the keymap
static layer_state_t get_layer_keys_state(void) {
    layer_state_t layers = 0;
    for (uint8_t i = 0; i < layer_key_count; i++)
        layers |= (layer_state_t)1 << layer_keys[i].layer;
    return layers;
}
