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

#include "oneshot_mods.h"

// Like QMK, a waiting modifier ends after ONESHOT_TIMEOUT only when it is
// defined and positive
#if defined(ONESHOT_TIMEOUT) && ONESHOT_TIMEOUT > 0
#    define WAITING_MOD_TIMES_OUT
#endif

#define ONESHOT_KEY_COUNT \
    (ONESHOT_MOD_KEYCODES_END - ONESHOT_MOD_KEYCODES_START)

// The modifier of each one-shot modifier key, at the index of its keycode
// from ONESHOT_MOD_KEYCODES_START
static const uint8_t oneshot_key_mods[] = {
    [OSH_LSFT - ONESHOT_MOD_KEYCODES_START] = MOD_BIT(KC_LSFT),
    [OSH_RSFT - ONESHOT_MOD_KEYCODES_START] = MOD_BIT(KC_RSFT),
    [OSH_LCTL - ONESHOT_MOD_KEYCODES_START] = MOD_BIT(KC_LCTL),
    [OSH_RCTL - ONESHOT_MOD_KEYCODES_START] = MOD_BIT(KC_RCTL),
    [OSH_LALT - ONESHOT_MOD_KEYCODES_START] = MOD_BIT(KC_LALT),
    [OSH_RALT - ONESHOT_MOD_KEYCODES_START] = MOD_BIT(KC_RALT),
};

_Static_assert(ARRAY_SIZE(oneshot_key_mods) == ONESHOT_KEY_COUNT,
               "oneshot_key_mods must give the modifier of the last "
               "one-shot modifier key");

// The key sends its modifier to the host like a regular modifier key, from
// its press to its release. A tap also leaves the modifier waiting in the
// keyboard, which sends it again with the next key.
typedef struct {
    bool     held;
    uint16_t pressed_at;
    // Another key was pressed since the press of the key
    bool used;
    // Pressed while its modifier was waiting
    bool cancels_on_tap;
    bool waiting;
#ifdef WAITING_MOD_TIMES_OUT
    uint16_t waiting_since;
#endif
} oneshot_key_t;

static oneshot_key_t oneshot_keys[ONESHOT_KEY_COUNT];

static uint8_t notified_waiting_mods = 0;

#ifdef WAITING_MOD_TIMES_OUT
static bool is_expired(const oneshot_key_t *key);
#endif
static bool process_oneshot_mod_key(uint16_t keycode, keyrecord_t *record);
static bool is_ignored_key(uint16_t keycode);
static void use_oneshot_mods(void);
static void end_waiting_mods(void);
static void notify_waiting_mods(void);
static void press_oneshot_key(oneshot_key_t *key, uint8_t mod);
static void release_oneshot_key(oneshot_key_t *key, uint8_t mod);
static bool is_tap(const oneshot_key_t *key);
static void use_oneshot_key(oneshot_key_t *key, uint8_t mod);
static void end_waiting_mod(oneshot_key_t *key, uint8_t mod);
static bool toggles_caps_lock(uint8_t mod);
static void toggle_caps_lock(uint8_t mod);
static void wait_with_mod(oneshot_key_t *key);
static uint8_t get_mirror_mod(uint8_t mod);
static uint8_t get_waiting_mods(void);

bool is_oneshot_mod_key(uint16_t keycode) {
    return keycode >= ONESHOT_MOD_KEYCODES_START &&
           keycode < ONESHOT_MOD_KEYCODES_END;
}

// The press of a key uses the held modifiers, and sends the waiting
// modifiers with it, unless it is a regular modifier key. The caller must
// not pass the keys that must not use them, such as the layer keys.
bool process_oneshot_mods(uint16_t keycode, keyrecord_t *record) {
    if (is_oneshot_mod_key(keycode))
        return process_oneshot_mod_key(keycode, record);
    if (record->event.pressed && !is_ignored_key(keycode))
        use_oneshot_mods();
    return true;
}

// The waiting modifiers apply to the key that QMK has just processed, and
// end after it, unless that key is a regular modifier key
void post_process_oneshot_mods(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || is_ignored_key(keycode)) return;
    end_waiting_mods();
}

void end_expired_oneshot_mods(void) {
#ifdef WAITING_MOD_TIMES_OUT
    uint8_t expired_mods = 0;
    for (uint8_t i = 0; i < ONESHOT_KEY_COUNT; i++)
        if (is_expired(&oneshot_keys[i]))
            expired_mods |= oneshot_key_mods[i];
    if (expired_mods == 0) return;
    for (uint8_t i = 0; i < ONESHOT_KEY_COUNT; i++)
        if (expired_mods & oneshot_key_mods[i])
            oneshot_keys[i].waiting = false;
    notify_waiting_mods();
    oneshot_mods_expired_keymap(expired_mods);
#endif
}

__attribute__((weak)) void oneshot_mods_changed_keymap(
    uint8_t waiting_mods) {}

#ifdef WAITING_MOD_TIMES_OUT
static bool is_expired(const oneshot_key_t *key) {
    return key->waiting &&
           timer_elapsed(key->waiting_since) >= ONESHOT_TIMEOUT;
}
#endif

__attribute__((weak)) void oneshot_mods_expired_keymap(
    uint8_t expired_mods) {}

// Like the process functions of QMK, it returns false, so that QMK does not
// process the key.
static bool process_oneshot_mod_key(uint16_t keycode, keyrecord_t *record) {
    uint8_t index = keycode - ONESHOT_MOD_KEYCODES_START;
    if (record->event.pressed)
        press_oneshot_key(&oneshot_keys[index], oneshot_key_mods[index]);
    else
        release_oneshot_key(&oneshot_keys[index], oneshot_key_mods[index]);
    notify_waiting_mods();
    return false;
}

// A regular modifier key does not use the one-shot modifiers
static bool is_ignored_key(uint16_t keycode) {
    return IS_MODIFIER_KEYCODE(keycode);
}

static void use_oneshot_mods(void) {
    for (uint8_t i = 0; i < ONESHOT_KEY_COUNT; i++)
        use_oneshot_key(&oneshot_keys[i], oneshot_key_mods[i]);
}

static void end_waiting_mods(void) {
    for (uint8_t i = 0; i < ONESHOT_KEY_COUNT; i++)
        end_waiting_mod(&oneshot_keys[i], oneshot_key_mods[i]);
    notify_waiting_mods();
}

static void notify_waiting_mods(void) {
    uint8_t waiting_mods = get_waiting_mods();
    if (waiting_mods == notified_waiting_mods) return;
    notified_waiting_mods = waiting_mods;
    oneshot_mods_changed_keymap(waiting_mods);
}

// The modifier is sent to the host on the press, without waiting to tell a
// tap from a hold
static void press_oneshot_key(oneshot_key_t *key, uint8_t mod) {
    key->held           = true;
    key->pressed_at     = timer_read();
    key->used           = false;
    key->cancels_on_tap = key->waiting;
    register_mods(mod);
}

// A tap leaves the modifier waiting, unless it is a tap on a key whose
// modifier was waiting, which cancels the waiting modifier, or a tap that
// toggles Caps Lock
static void release_oneshot_key(oneshot_key_t *key, uint8_t mod) {
    key->held = false;
    unregister_mods(mod);
    if (!is_tap(key)) return;
    if (key->cancels_on_tap)
        key->waiting = false;
    else if (toggles_caps_lock(mod))
        toggle_caps_lock(mod);
    else
        wait_with_mod(key);
}

// A tap is a press shorter than TAPPING_TERM during which no other key was
// pressed
static bool is_tap(const oneshot_key_t *key) {
    return !key->used && timer_elapsed(key->pressed_at) < TAPPING_TERM;
}

static void use_oneshot_key(oneshot_key_t *key, uint8_t mod) {
    if (key->held) key->used = true;
    if (key->waiting) register_mods(mod);
}

// The modifier stays sent while the key is held
static void end_waiting_mod(oneshot_key_t *key, uint8_t mod) {
    if (!key->waiting) return;
    key->waiting = false;
    if (!key->held) unregister_mods(mod);
}

// A tap on a one-shot Shift toggles Caps Lock when Caps Lock is on, or when
// the host sees the Shift of the other side held. The host reports the
// state of Caps Lock through the keyboard LEDs.
static bool toggles_caps_lock(uint8_t mod) {
    if (mod != MOD_BIT(KC_LSFT) && mod != MOD_BIT(KC_RSFT)) return false;
    if (host_keyboard_led_state().caps_lock) return true;
    return (get_mods() & get_mirror_mod(mod)) != 0;
}

// Ends a waiting Shift of the other side, then sends Caps Lock
static void toggle_caps_lock(uint8_t mod) {
    for (uint8_t i = 0; i < ONESHOT_KEY_COUNT; i++)
        if (oneshot_key_mods[i] == get_mirror_mod(mod))
            oneshot_keys[i].waiting = false;
    tap_code(KC_CAPS);
}

static void wait_with_mod(oneshot_key_t *key) {
    key->waiting = true;
#ifdef WAITING_MOD_TIMES_OUT
    key->waiting_since = timer_read();
#endif
}

// The 8-bit modifiers hold the left side in the low four bits and the right
// side in the high four bits
static uint8_t get_mirror_mod(uint8_t mod) {
    return (uint8_t)(mod << 4 | mod >> 4);
}

static uint8_t get_waiting_mods(void) {
    uint8_t waiting_mods = 0;
    for (uint8_t i = 0; i < ONESHOT_KEY_COUNT; i++)
        if (oneshot_keys[i].waiting) waiting_mods |= oneshot_key_mods[i];
    return waiting_mods;
}
