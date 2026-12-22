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

#include <algorithm>
#include <string>
#include <vector>

#include "test_common.hpp"

extern "C" {
#include "bwpo_keycodes.h"
}

using testing::_;
using testing::ElementsAre;
using testing::NiceMock;

// Longer than a tap
static const unsigned HOLD = TAPPING_TERM + 50;

class LatchKeys : public TestFixture {
   protected:
    // Keys that the host received, each with the modifiers that applied to
    // it, such as "S(KC_A)"
    std::vector<std::string> received;

    void SetUp() override {
        ON_CALL(driver, send_keyboard_mock(_))
            .WillByDefault([this](report_keyboard_t &report) {
                add_new_keys(report);
                previous_report = report;
            });
    }

    void press(KeymapKey &key) {
        key.press();
        idle_for(10);
    }

    void release(KeymapKey &key) {
        key.release();
        idle_for(10);
    }

    void tap(KeymapKey &key) {
        press(key);
        release(key);
    }

   private:
    NiceMock<TestDriver> driver;
    report_keyboard_t    previous_report = {};

    void add_new_keys(const report_keyboard_t &report) {
        for (uint8_t key : report.keys)
            if (key != KC_NO && !is_in_report(key, previous_report))
                received.push_back(
                    get_keycode_string(add_mods(key, report.mods)));
    }

    static bool is_in_report(uint8_t key, const report_keyboard_t &report) {
        return std::find(std::begin(report.keys), std::end(report.keys),
                         key) != std::end(report.keys);
    }

    // A QMK keycode holds left modifiers or right modifiers, not both
    static uint16_t add_mods(uint8_t key, uint8_t mods) {
        uint8_t right_mods = mods >> 4;
        if (right_mods != 0) return QK_RMODS_MIN | right_mods << 8 | key;
        return mods << 8 | key;
    }
};

TEST_F(LatchKeys, TappedModifierAppliesToNextKeyOnly) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey a(0, 1, 0, KC_A);
    KeymapKey b(0, 2, 0, KC_B);
    set_keymap({shift, a, b});

    tap(shift);
    tap(a);
    tap(b);

    EXPECT_THAT(received, ElementsAre("S(KC_A)", "KC_B"));
}

TEST_F(LatchKeys, TappedModifierExpires) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey a(0, 1, 0, KC_A);
    set_keymap({shift, a});

    tap(shift);
    idle_for(LATCH_TIMEOUT);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_A"));
}

TEST_F(LatchKeys, HeldModifierDoesNotLatch) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey a(0, 1, 0, KC_A);
    set_keymap({shift, a});

    press(shift);
    idle_for(HOLD);
    release(shift);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_A"));
}

// A 16-bit timer returns to zero after 65536 ms
TEST_F(LatchKeys, ModifierHeldForMoreThanAMinuteDoesNotLatch) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey a(0, 1, 0, KC_A);
    set_keymap({shift, a});

    press(shift);
    idle_for(UINT16_MAX);
    release(shift);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_A"));
}

TEST_F(LatchKeys, TappedShiftEndsAfterKeyOverride) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey comma(0, 1, 0, KC_COMM);
    KeymapKey a(0, 2, 0, KC_A);
    set_keymap({shift, comma, a});

    tap(shift);
    tap(comma);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_SCLN", "KC_A"));
}

TEST_F(LatchKeys, TappedShiftDoesNotStayPressedAfterKeyOverride) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey comma(0, 1, 0, KC_COMM);
    KeymapKey a(0, 2, 0, KC_A);
    KeymapKey b(0, 3, 0, KC_B);
    set_keymap({shift, comma, a, b});

    tap(shift);
    tap(comma);
    idle_for(LATCH_TIMEOUT);
    tap(a);
    tap(b);

    EXPECT_THAT(received, ElementsAre("KC_SCLN", "KC_A", "KC_B"));
}

// The comma key is transparent on the latched layer, so the key override of
// layer 0 applies to it
TEST_F(LatchKeys, TappedLayerEndsAfterKeyOverride) {
    KeymapKey shift(0, 0, 0, LA_LSFT);
    KeymapKey layer(0, 1, 0, LA_LAYER(1));
    KeymapKey comma(0, 2, 0, KC_COMM);
    KeymapKey a(0, 3, 0, KC_A);
    set_keymap({shift, layer, comma, a, KeymapKey(1, 0, 0, KC_TRNS),
                KeymapKey(1, 1, 0, KC_TRNS), KeymapKey(1, 2, 0, KC_TRNS),
                KeymapKey(1, 3, 0, KC_B)});

    tap(layer);
    tap(shift);
    tap(comma);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_SCLN", "KC_A"));
}

TEST_F(LatchKeys, ModifierAppliesUntilItsLastHeldKeyIsReleased) {
    KeymapKey left(0, 0, 0, LA_RALT);
    KeymapKey right(0, 1, 0, LA_RALT);
    KeymapKey a(0, 2, 0, KC_A);
    KeymapKey b(0, 3, 0, KC_B);
    KeymapKey c(0, 4, 0, KC_C);
    set_keymap({left, right, a, b, c});

    press(right);
    tap(a);
    press(left);
    idle_for(HOLD);
    release(right);
    tap(b);
    release(left);
    tap(c);

    EXPECT_THAT(received, ElementsAre("RALT(KC_A)", "RALT(KC_B)", "KC_C"));
}

TEST_F(LatchKeys, ModifierUsedWithItsSecondKeyDoesNotLatch) {
    KeymapKey left(0, 0, 0, LA_RALT);
    KeymapKey right(0, 1, 0, LA_RALT);
    KeymapKey a(0, 2, 0, KC_A);
    KeymapKey b(0, 3, 0, KC_B);
    KeymapKey c(0, 4, 0, KC_C);
    set_keymap({left, right, a, b, c});

    press(right);
    tap(a);
    press(left);
    release(right);
    tap(b);
    release(left);
    tap(c);

    EXPECT_THAT(received, ElementsAre("RALT(KC_A)", "RALT(KC_B)", "KC_C"));
}

TEST_F(LatchKeys, SecondKeyTappedAcrossReleaseOfFirstLatches) {
    KeymapKey left(0, 0, 0, LA_RALT);
    KeymapKey right(0, 1, 0, LA_RALT);
    KeymapKey a(0, 2, 0, KC_A);
    KeymapKey b(0, 3, 0, KC_B);
    KeymapKey c(0, 4, 0, KC_C);
    set_keymap({left, right, a, b, c});

    press(right);
    tap(a);
    press(left);
    release(right);
    release(left);
    tap(b);
    tap(c);

    EXPECT_THAT(received, ElementsAre("RALT(KC_A)", "RALT(KC_B)", "KC_C"));
}
