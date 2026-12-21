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

#define MOD_KEY_COUNT (LATCH_MOD_KEYCODES_END - LATCH_MOD_KEYCODES_START)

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

_Static_assert(ARRAY_SIZE(key_mods) == MOD_KEY_COUNT,
               "key_mods must give the modifier of the last "
               "latch modifier key");

// The key sends its modifier to the host like a regular modifier key, from
// its press to its release. A tap also latches the modifier in the
// keyboard, which sends it again with the next key.
typedef struct {
    bool        held;
    key_press_t press;
    // Pressed while its modifier was latched
    bool    cancels_on_tap;
    latch_t latch;
} latch_mod_key_t;

static latch_mod_key_t mod_keys[MOD_KEY_COUNT];

static uint8_t notified_latched_mods = 0;

static bool    is_latch_mod_key(uint16_t keycode);
static bool    process_latch_mod_key(uint16_t keycode, keyrecord_t *record);
static bool    is_ignored_key(uint16_t keycode);
static void    use_latch_mods(void);
static void    end_latched_mods(void);
static void    notify_latched_mods(void);
static void    press_mod_key(latch_mod_key_t *key, uint8_t mod);
static void    release_mod_key(latch_mod_key_t *key, uint8_t mod);
static void    use_mod_key(latch_mod_key_t *key, uint8_t mod);
static void    end_latched_mod(latch_mod_key_t *key, uint8_t mod);
static bool    toggles_caps_lock(uint8_t mod);
static void    toggle_caps_lock(uint8_t mod);
static uint8_t get_mirror_mod(uint8_t mod);
static uint8_t get_latched_mods(void);

// The press of a key uses the held modifiers, and sends the latched
// modifiers with it, unless it is a regular modifier key. The caller must
// not pass the keys that must not use them, such as the layer keys.
bool process_latch_mods(uint16_t keycode, keyrecord_t *record) {
    if (is_latch_mod_key(keycode))
        return process_latch_mod_key(keycode, record);
    if (record->event.pressed && !is_ignored_key(keycode)) use_latch_mods();
    return true;
}

// The latched modifiers apply to the key that QMK has just processed, and
// end after it, unless that key is a regular modifier key
void post_process_latch_mods(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || is_ignored_key(keycode)) return;
    end_latched_mods();
}

void end_expired_latched_mods(void) {
    uint8_t expired_mods = 0;
    for (uint8_t i = 0; i < MOD_KEY_COUNT; i++)
        if (is_latch_expired(&mod_keys[i].latch))
            expired_mods |= key_mods[i];
    if (expired_mods == 0) return;
    for (uint8_t i = 0; i < MOD_KEY_COUNT; i++)
        if (expired_mods & key_mods[i]) end_latch(&mod_keys[i].latch);
    notify_latched_mods();
    latched_mods_expired_keymap(expired_mods);
}

__attribute__((weak)) void latched_mods_changed_keymap(
    uint8_t latched_mods) {}

__attribute__((weak)) void latched_mods_expired_keymap(
    uint8_t expired_mods) {}

static bool is_latch_mod_key(uint16_t keycode) {
    return keycode >= LATCH_MOD_KEYCODES_START &&
           keycode < LATCH_MOD_KEYCODES_END;
}

// Like the process functions of QMK, it returns false, so that QMK does not
// process the key.
static bool process_latch_mod_key(uint16_t keycode, keyrecord_t *record) {
    uint8_t index = keycode - LATCH_MOD_KEYCODES_START;
    if (record->event.pressed)
        press_mod_key(&mod_keys[index], key_mods[index]);
    else
        release_mod_key(&mod_keys[index], key_mods[index]);
    notify_latched_mods();
    return false;
}

// A regular modifier key does not use the latch modifiers
static bool is_ignored_key(uint16_t keycode) {
    return IS_MODIFIER_KEYCODE(keycode);
}

static void use_latch_mods(void) {
    for (uint8_t i = 0; i < MOD_KEY_COUNT; i++)
        use_mod_key(&mod_keys[i], key_mods[i]);
}

static void end_latched_mods(void) {
    for (uint8_t i = 0; i < MOD_KEY_COUNT; i++)
        end_latched_mod(&mod_keys[i], key_mods[i]);
    notify_latched_mods();
}

static void notify_latched_mods(void) {
    uint8_t latched_mods = get_latched_mods();
    if (latched_mods == notified_latched_mods) return;
    notified_latched_mods = latched_mods;
    latched_mods_changed_keymap(latched_mods);
}

// The modifier is sent to the host on the press, without waiting to tell a
// tap from a hold
static void press_mod_key(latch_mod_key_t *key, uint8_t mod) {
    key->held           = true;
    key->cancels_on_tap = key->latch.latched;
    start_key_press(&key->press);
    register_mods(mod);
}

// A tap latches the modifier, unless it is a tap on a key whose modifier
// was latched, which cancels the latched modifier, or a tap that
// toggles Caps Lock
static void release_mod_key(latch_mod_key_t *key, uint8_t mod) {
    key->held = false;
    unregister_mods(mod);
    if (!is_tap(&key->press)) return;
    if (key->cancels_on_tap)
        end_latch(&key->latch);
    else if (toggles_caps_lock(mod))
        toggle_caps_lock(mod);
    else
        start_latch(&key->latch);
}

static void use_mod_key(latch_mod_key_t *key, uint8_t mod) {
    if (key->held) set_other_key_pressed(&key->press);
    if (key->latch.latched) register_mods(mod);
}

// The modifier stays sent while the key is held
static void end_latched_mod(latch_mod_key_t *key, uint8_t mod) {
    if (!key->latch.latched) return;
    end_latch(&key->latch);
    if (!key->held) unregister_mods(mod);
}

// A tap on a latch Shift key toggles Caps Lock when Caps Lock is on, or
// when the host sees the Shift of the other side held. The host reports the
// state of Caps Lock through the keyboard LEDs.
static bool toggles_caps_lock(uint8_t mod) {
    if (mod != MOD_BIT(KC_LSFT) && mod != MOD_BIT(KC_RSFT)) return false;
    if (host_keyboard_led_state().caps_lock) return true;
    return (get_mods() & get_mirror_mod(mod)) != 0;
}

// Ends a latched Shift of the other side, then sends Caps Lock
static void toggle_caps_lock(uint8_t mod) {
    for (uint8_t i = 0; i < MOD_KEY_COUNT; i++)
        if (key_mods[i] == get_mirror_mod(mod))
            end_latch(&mod_keys[i].latch);
    tap_code(KC_CAPS);
}

// The 8-bit modifiers hold the left side in the low four bits and the right
// side in the high four bits
static uint8_t get_mirror_mod(uint8_t mod) {
    return (uint8_t)(mod << 4 | mod >> 4);
}

static uint8_t get_latched_mods(void) {
    uint8_t latched_mods = 0;
    for (uint8_t i = 0; i < MOD_KEY_COUNT; i++)
        if (mod_keys[i].latch.latched) latched_mods |= key_mods[i];
    return latched_mods;
}
