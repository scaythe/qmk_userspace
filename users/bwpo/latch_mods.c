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

#include "latch_mods.h"
#include "latch_keys.h"

// Number of latch modifier keys that can be held or latched at the same
// time
#define MAX_MOD_KEYS 8

// The modifier of each latch modifier key, at the index of its keycode
// from LATCH_MOD_KEYCODES_START
static const uint8_t key_mods[] = {
    [LA_LSFT - LATCH_MOD_KEYCODES_START] = MOD_BIT(KC_LSFT),
    [LA_RSFT - LATCH_MOD_KEYCODES_START] = MOD_BIT(KC_RSFT),
    [LA_LCTL - LATCH_MOD_KEYCODES_START] = MOD_BIT(KC_LCTL),
    [LA_RCTL - LATCH_MOD_KEYCODES_START] = MOD_BIT(KC_RCTL),
    [LA_LALT - LATCH_MOD_KEYCODES_START] = MOD_BIT(KC_LALT),
    [LA_RALT - LATCH_MOD_KEYCODES_START] = MOD_BIT(KC_RALT),
};

_Static_assert(ARRAY_SIZE(key_mods) ==
                   LATCH_MOD_KEYCODES_END - LATCH_MOD_KEYCODES_START,
               "key_mods must give the modifier of the last "
               "latch modifier key");

// The key sends its modifier to the host like a regular modifier key, from
// its press to its release. Its release can also latch the modifier in the
// keyboard, which sends it again with the next key.
//
// Several keys of the keymap can have the same modifier, so the position of
// a key identifies it.
typedef struct {
    keypos_t   position;
    uint8_t    mod;
    latching_t latching;
    // Started on the release of a latching press
    latch_t latch;
} latch_mod_key_t;

// From the oldest pressed to the last pressed
static latch_mod_key_t mod_keys[MAX_MOD_KEYS];
static uint8_t         mod_key_count = 0;

static uint8_t notified_latched_mods = 0;

static latch_mod_key_t *find_latched_mod_key(void);
static bool process_latch_mod_key(uint16_t keycode, keyrecord_t *record);
static void use_mod_keys(void);
static void use_mod_key(latch_mod_key_t *key);
static void use_latched_mod(latch_mod_key_t *key);
static void press_mod_key(uint8_t mod, keypos_t position);
static bool is_latched_mod(uint8_t mod);
static void release_mod_key(keypos_t position);
static latch_mod_key_t *find_held_mod_key(keypos_t position);
static bool    is_mod_held_by_another_key(const latch_mod_key_t *key);
static bool    latches_mod(const latch_mod_key_t *key);
static void    remove_latched_mod_keys(uint8_t mods);
static void    remove_mod_key(const latch_mod_key_t *key);
static void    notify_latched_mods(void);
static uint8_t get_latched_mods(void);

bool process_latch_mods(uint16_t keycode, keyrecord_t *record) {
    if (is_latch_mod_key(keycode))
        return process_latch_mod_key(keycode, record);
    if (record->event.pressed && is_action_key(keycode)) use_mod_keys();
    return true;
}

// An action key uses all the latched modifiers together
void end_used_latched_mods(void) {
    latch_mod_key_t *key = find_latched_mod_key();
    if (key == NULL || !key->latch.used) return;
    uint8_t latched_mods = get_latched_mods();
    remove_latched_mod_keys(latched_mods);
    unregister_mods(latched_mods);
    notify_latched_mods();
}

// The latched modifiers all expire together
void end_expired_latched_mods(void) {
    latch_mod_key_t *key = find_latched_mod_key();
    if (key == NULL || !is_latch_expired(&key->latch)) return;
    remove_latched_mod_keys(get_latched_mods());
    notify_latched_mods();
    latched_mods_expired_keymap();
}

void cancel_held_latch_mods_latching(void) {
    for (uint8_t i = 0; i < mod_key_count; i++)
        cancel_latching(&mod_keys[i].latching);
}

__attribute__((weak)) void latched_mods_changed_keymap(
    uint8_t latched_mods) {}

__attribute__((weak)) void latched_mods_expired_keymap(void) {}

static latch_mod_key_t *find_latched_mod_key(void) {
    for (uint8_t i = 0; i < mod_key_count; i++)
        if (mod_keys[i].latch.latched) return &mod_keys[i];
    return NULL;
}

// Like the process functions of QMK, it returns false, so that QMK does not
// process the key.
static bool process_latch_mod_key(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed)
        press_mod_key(key_mods[keycode - LATCH_MOD_KEYCODES_START],
                      record->event.key);
    else
        release_mod_key(record->event.key);
    notify_latched_mods();
    return false;
}

// The press of an action key cancels the latching of the held modifiers,
// and sends the latched modifiers with it
static void use_mod_keys(void) {
    for (uint8_t i = 0; i < mod_key_count; i++)
        use_mod_key(&mod_keys[i]);
}

static void use_mod_key(latch_mod_key_t *key) {
    if (key->latch.latched)
        use_latched_mod(key);
    else
        cancel_latching(&key->latching);
}

static void use_latched_mod(latch_mod_key_t *key) {
    use_latch(&key->latch);
    register_mods(key->mod);
}

// The modifier is sent to the host on the press, without waiting for the
// release. When MAX_MOD_KEYS latch modifier keys are already held or
// latched, the key does nothing.
static void press_mod_key(uint8_t mod, keypos_t position) {
    latch_mod_key_t key = {.position = position, .mod = mod};
    start_latching(&key.latching, is_latched_mod(mod));
    remove_latched_mod_keys(mod);
    if (mod_key_count == MAX_MOD_KEYS) return;
    mod_keys[mod_key_count++] = key;
    register_mods(mod);
}

static bool is_latched_mod(uint8_t mod) {
    return (get_latched_mods() & mod) != 0;
}

// While another held key has the same modifier, the modifier stays sent to
// the host, and the key latches nothing
static void release_mod_key(keypos_t position) {
    latch_mod_key_t *key = find_held_mod_key(position);
    if (key == NULL) return;
    if (!is_mod_held_by_another_key(key)) unregister_mods(key->mod);
    if (latches_mod(key))
        start_latch(&key->latch);
    else
        remove_mod_key(key);
}

static latch_mod_key_t *find_held_mod_key(keypos_t position) {
    for (uint8_t i = 0; i < mod_key_count; i++)
        if (!mod_keys[i].latch.latched &&
            KEYEQ(mod_keys[i].position, position))
            return &mod_keys[i];
    return NULL;
}

static bool is_mod_held_by_another_key(const latch_mod_key_t *key) {
    for (uint8_t i = 0; i < mod_key_count; i++)
        if (&mod_keys[i] != key && !mod_keys[i].latch.latched &&
            mod_keys[i].mod == key->mod)
            return true;
    return false;
}

static bool latches_mod(const latch_mod_key_t *key) {
    return is_latching(&key->latching) && !is_mod_held_by_another_key(key);
}

static void remove_latched_mod_keys(uint8_t mods) {
    for (uint8_t i = mod_key_count; i > 0; i--)
        if (mod_keys[i - 1].latch.latched && (mod_keys[i - 1].mod & mods))
            remove_mod_key(&mod_keys[i - 1]);
}

static void remove_mod_key(const latch_mod_key_t *key) {
    uint8_t index = key - mod_keys;
    for (uint8_t i = index; i + 1 < mod_key_count; i++)
        mod_keys[i] = mod_keys[i + 1];
    mod_key_count--;
}

static void notify_latched_mods(void) {
    uint8_t latched_mods = get_latched_mods();
    if (latched_mods == notified_latched_mods) return;
    notified_latched_mods = latched_mods;
    latched_mods_changed_keymap(latched_mods);
}

static uint8_t get_latched_mods(void) {
    uint8_t latched_mods = 0;
    for (uint8_t i = 0; i < mod_key_count; i++)
        if (mod_keys[i].latch.latched) latched_mods |= mod_keys[i].mod;
    return latched_mods;
}
