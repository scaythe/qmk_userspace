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
#include "bwpo_layers.h"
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
        // The start of the keyboard, before the first test of a fixture,
        // turns on the home row mods, which most of the test keymaps lack
        layer_clear();
    }

    void TearDown() override {
        default_layer_set(LAYER_BIT(_HOST));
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

// On the BWPO A layer, a key override sends a semicolon for Shift and the
// comma key
TEST_F(LatchKeys, TappedShiftEndsAfterKeyOverride) {
    KeymapKey shift(_BWPO_FOR_AZERTY, 0, 0, LA_LSFT);
    KeymapKey comma(_BWPO_FOR_AZERTY, 1, 0, KC_M);
    KeymapKey a(_BWPO_FOR_AZERTY, 2, 0, KC_Q);
    set_keymap({shift, comma, a});
    default_layer_set(LAYER_BIT(_BWPO_FOR_AZERTY));

    tap(shift);
    tap(comma);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_COMM", "KC_Q"));
}

TEST_F(LatchKeys, TappedShiftDoesNotStayPressedAfterKeyOverride) {
    KeymapKey shift(_BWPO_FOR_AZERTY, 0, 0, LA_LSFT);
    KeymapKey comma(_BWPO_FOR_AZERTY, 1, 0, KC_M);
    KeymapKey a(_BWPO_FOR_AZERTY, 2, 0, KC_Q);
    KeymapKey b(_BWPO_FOR_AZERTY, 3, 0, KC_B);
    set_keymap({shift, comma, a, b});
    default_layer_set(LAYER_BIT(_BWPO_FOR_AZERTY));

    tap(shift);
    tap(comma);
    idle_for(LATCH_TIMEOUT);
    tap(a);
    tap(b);

    EXPECT_THAT(received, ElementsAre("KC_COMM", "KC_Q", "KC_B"));
}

// The apostrophe key is transparent on the symbol layer, so the key
// override of the BWPO A layer applies to it, and sends a question mark
TEST_F(LatchKeys, TappedLayerEndsAfterKeyOverride) {
    KeymapKey shift(_BWPO_FOR_AZERTY, 0, 0, LA_LSFT);
    KeymapKey symbol(_BWPO_FOR_AZERTY, 1, 0, LA_LAYER(_BFA_SYMB));
    KeymapKey apostrophe(_BWPO_FOR_AZERTY, 2, 0, KC_4);
    KeymapKey a(_BWPO_FOR_AZERTY, 3, 0, KC_Q);
    set_keymap({shift, symbol, apostrophe, a,
                KeymapKey(_BFA_SYMB, 0, 0, KC_TRNS),
                KeymapKey(_BFA_SYMB, 1, 0, KC_TRNS),
                KeymapKey(_BFA_SYMB, 2, 0, KC_TRNS),
                KeymapKey(_BFA_SYMB, 3, 0, KC_0)});
    default_layer_set(LAYER_BIT(_BWPO_FOR_AZERTY));

    tap(symbol);
    tap(shift);
    tap(apostrophe);
    tap(a);

    EXPECT_THAT(received, ElementsAre("S(KC_M)", "KC_Q"));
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

class LockedLayers : public LatchKeys {
   protected:
    KeymapKey navnum   = KeymapKey(_HOST, 0, 0, NAVNUM);
    KeymapKey function = KeymapKey(_HOST, 1, 0, FUNCTION);
    KeymapKey shift    = KeymapKey(_HOST, 2, 0, LA_LSFT);
    KeymapKey lock     = KeymapKey(_HOST, 3, 0, KC_P);
    KeymapKey a        = KeymapKey(_HOST, 4, 0, KC_A);

    void SetUp() override {
        LatchKeys::SetUp();
        set_keymap({navnum, function, shift, lock, a,
                    KeymapKey(_NAVNUM, 0, 0, KC_TRNS),
                    KeymapKey(_NAVNUM, 1, 0, KC_TRNS),
                    KeymapKey(_NAVNUM, 2, 0, KC_TRNS),
                    KeymapKey(_NAVNUM, 3, 0, LAYER_LOCK),
                    KeymapKey(_NAVNUM, 4, 0, KC_1),
                    KeymapKey(_FUNCTION, 0, 0, KC_TRNS),
                    KeymapKey(_FUNCTION, 1, 0, KC_TRNS),
                    KeymapKey(_FUNCTION, 2, 0, KC_TRNS),
                    KeymapKey(_FUNCTION, 3, 0, KC_TRNS),
                    KeymapKey(_FUNCTION, 4, 0, KC_F1)});
    }

    // The keyboard keeps the lock from one test to the next
    void TearDown() override {
        if (layer_state_is(_NAVNUM)) tap(lock);
        LatchKeys::TearDown();
    }
};

TEST_F(LockedLayers, LatchedLayerStaysOnWhenLocked) {
    tap(navnum);
    tap(lock);
    tap(a);
    idle_for(LATCH_TIMEOUT);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_1", "KC_1"));
}

TEST_F(LockedLayers, HeldLayerStaysOnWhenLocked) {
    press(navnum);
    tap(lock);
    release(navnum);
    tap(a);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_1", "KC_1"));
}

TEST_F(LockedLayers, LayerLockEndsLock) {
    tap(navnum);
    tap(lock);
    tap(a);
    tap(lock);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_1", "KC_A"));
}

TEST_F(LockedLayers, KeyOfLockedLayerEndsLockWithoutLatching) {
    tap(navnum);
    tap(lock);
    tap(a);
    tap(navnum);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_1", "KC_A"));
}

TEST_F(LockedLayers, KeyOfAnotherLayerEndsLockAndLatches) {
    tap(navnum);
    tap(lock);
    tap(a);
    tap(function);
    tap(a);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_1", "KC_F1", "KC_A"));
}

TEST_F(LockedLayers, LayerLockKeepsLatchedModifier) {
    tap(shift);
    tap(navnum);
    tap(lock);
    tap(a);
    tap(a);

    EXPECT_THAT(received, ElementsAre("S(KC_1)", "KC_1"));
}

// A layer that completes another layer on a base layer
struct CompletingLayer {
    std::string name;
    uint8_t     base_layer;
    uint8_t     layer;
    uint8_t     completing_layer;
};

class CompletingLayers
    : public LatchKeys,
      public testing::WithParamInterface<CompletingLayer> {
   protected:
    KeymapKey layer_key =
        KeymapKey(_HOST, 0, 0, LA_LAYER(GetParam().layer));
    KeymapKey a = KeymapKey(_HOST, 1, 0, KC_A);

    void SetUp() override {
        LatchKeys::SetUp();
        set_keymap({layer_key, a,
                    KeymapKey(GetParam().base_layer, 0, 0, KC_TRNS),
                    KeymapKey(GetParam().base_layer, 1, 0, KC_TRNS),
                    KeymapKey(GetParam().layer, 0, 0, KC_TRNS),
                    KeymapKey(GetParam().layer, 1, 0, KC_B),
                    KeymapKey(GetParam().completing_layer, 0, 0, KC_TRNS),
                    KeymapKey(GetParam().completing_layer, 1, 0, KC_C)});
    }
};

TEST_P(CompletingLayers, LayerAppliesAloneOnHost) {
    tap(layer_key);
    tap(a);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_B", "KC_A"));
}

TEST_P(CompletingLayers, CompletingLayerAppliesOnItsBaseLayer) {
    default_layer_set(LAYER_BIT(GetParam().base_layer));

    tap(layer_key);
    tap(a);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_C", "KC_A"));
}

INSTANTIATE_TEST_SUITE_P(
    BwpoLayers, CompletingLayers,
    testing::Values(
        CompletingLayer{"BwpoFunction", _BWPO, _FUNCTION, _BWPO_FUNCTION},
        CompletingLayer{"BwpoNavNum", _BWPO, _NAVNUM, _BWPO_NAVNUM},
        CompletingLayer{"QNavNum", _QWERTY, _NAVNUM, _Q_NAVNUM},
        CompletingLayer{"BfaNavNum", _BWPO_FOR_AZERTY, _NAVNUM,
                        _BFA_NAVNUM}),
    [](const testing::TestParamInfo<CompletingLayer> &info) {
        return info.param.name;
    });

// Longer than a tap on a home row mod
static const unsigned HOME_ROW_HOLD = HOME_ROW_MOD_TAPPING_TERM + 50;

class HomeRowMods : public LatchKeys {
   protected:
    KeymapKey navnum = KeymapKey(_HOST, 0, 0, NAVNUM);
    KeymapKey shift  = KeymapKey(_HOST, 1, 0, LA_LSFT);
    KeymapKey ctrl_k = KeymapKey(_HOST, 2, 0, LCTL_T(KC_K));
    KeymapKey a      = KeymapKey(_HOST, 3, 0, KC_A);

    void SetUp() override {
        LatchKeys::SetUp();
        set_keymap({navnum, shift, ctrl_k, a,
                    KeymapKey(_NAVNUM, 0, 0, KC_TRNS),
                    KeymapKey(_NAVNUM, 1, 0, KC_TRNS),
                    KeymapKey(_NAVNUM, 2, 0, LCTL_T(KC_5)),
                    KeymapKey(_NAVNUM, 3, 0, KC_LEFT)});
    }
};

TEST_F(HomeRowMods, HeldKeySendsItsModifier) {
    press(ctrl_k);
    idle_for(HOME_ROW_HOLD);
    tap(a);
    release(ctrl_k);
    tap(a);

    EXPECT_THAT(received, ElementsAre("C(KC_A)", "KC_A"));
}

// Between the tapping term of the latch keys and that of the home row mods
TEST_F(HomeRowMods, KeyReleasedBeforeItsTappingTermSendsItsLetter) {
    press(ctrl_k);
    tap(a);
    idle_for(HOLD - 30);
    release(ctrl_k);

    EXPECT_THAT(received, ElementsAre("KC_K", "KC_A"));
}

TEST_F(HomeRowMods, HeldKeyKeepsLatchedModifier) {
    tap(shift);
    press(ctrl_k);
    idle_for(HOME_ROW_HOLD);
    tap(a);
    tap(a);
    release(ctrl_k);

    EXPECT_THAT(received,
                ElementsAre(get_keycode_string(C(S(KC_A))), "C(KC_A)"));
}

TEST_F(HomeRowMods, HeldKeyKeepsLatchedLayer) {
    tap(navnum);
    press(ctrl_k);
    idle_for(HOME_ROW_HOLD);
    tap(a);
    release(ctrl_k);
    tap(a);

    EXPECT_THAT(received, ElementsAre("C(KC_LEFT)", "KC_A"));
}

TEST_F(HomeRowMods, TappedKeyUsesLatchedModifier) {
    tap(shift);
    tap(ctrl_k);
    tap(a);

    EXPECT_THAT(received, ElementsAre("S(KC_K)", "KC_A"));
}

TEST_F(HomeRowMods, HeldModifierAppliesToKeyReleasedAfterIt) {
    press(shift);
    idle_for(HOLD);
    press(ctrl_k);
    release(shift);
    release(ctrl_k);
    tap(a);

    EXPECT_THAT(received, ElementsAre("S(KC_K)", "KC_A"));
}

TEST_F(HomeRowMods, HeldLayerAppliesToKeyReleasedAfterIt) {
    press(navnum);
    idle_for(HOLD);
    press(ctrl_k);
    release(navnum);
    release(ctrl_k);
    tap(a);

    EXPECT_THAT(received, ElementsAre("KC_5", "KC_A"));
}

// The home row mods on letters, turned off and on by a key of the keymap
class LetterHomeRowMods : public LatchKeys {
   protected:
    KeymapKey toggle = KeymapKey(_HOST, 0, 0, HOME_ROW_MODS);
    KeymapKey k      = KeymapKey(_HOST, 1, 0, KC_K);
    KeymapKey a      = KeymapKey(_HOST, 2, 0, KC_A);

    void SetUp() override {
        LatchKeys::SetUp();
        set_keymap({toggle, k, a, KeymapKey(_BWPO, 0, 0, KC_TRNS),
                    KeymapKey(_BWPO, 1, 0, KC_TRNS),
                    KeymapKey(_BWPO, 2, 0, KC_TRNS),
                    KeymapKey(_BWPO_FOR_AZERTY, 0, 0, KC_TRNS),
                    KeymapKey(_BWPO_FOR_AZERTY, 1, 0, KC_S),
                    KeymapKey(_BWPO_FOR_AZERTY, 2, 0, KC_Q),
                    KeymapKey(_HOME_ROW_MODS, 0, 0, KC_TRNS),
                    KeymapKey(_HOME_ROW_MODS, 1, 0, LCTL_T(KC_K)),
                    KeymapKey(_HOME_ROW_MODS, 2, 0, KC_TRNS)});
        keyboard_post_init_user();
    }

    void hold_k_and_tap_a() {
        press(k);
        idle_for(HOME_ROW_HOLD);
        tap(a);
        release(k);
    }
};

TEST_F(LetterHomeRowMods, AreOnAtStart) {
    hold_k_and_tap_a();

    EXPECT_THAT(received, ElementsAre("C(KC_A)"));
}

TEST_F(LetterHomeRowMods, ToggleTurnsThemOffThenOn) {
    tap(toggle);
    hold_k_and_tap_a();
    tap(toggle);
    hold_k_and_tap_a();

    EXPECT_THAT(received, ElementsAre("KC_K", "KC_A", "C(KC_A)"));
}

TEST_F(LetterHomeRowMods, ApplyOnBwpo) {
    default_layer_set(LAYER_BIT(_BWPO));

    hold_k_and_tap_a();

    EXPECT_THAT(received, ElementsAre("C(KC_A)"));
}

TEST_F(LetterHomeRowMods, DoNotApplyOnBwpoForAzerty) {
    default_layer_set(LAYER_BIT(_BWPO_FOR_AZERTY));

    hold_k_and_tap_a();

    EXPECT_THAT(received, ElementsAre("KC_S", "KC_Q"));
}

TEST_F(LetterHomeRowMods, ApplyAgainAfterBwpoForAzerty) {
    default_layer_set(LAYER_BIT(_BWPO_FOR_AZERTY));
    default_layer_set(LAYER_BIT(_HOST));

    hold_k_and_tap_a();

    EXPECT_THAT(received, ElementsAre("C(KC_A)"));
}

TEST_F(LetterHomeRowMods, LetterTypedJustAfterAnotherIsSentOnItsPress) {
    tap(a);
    press(k);

    EXPECT_THAT(received, ElementsAre("KC_A", "KC_K"));

    release(k);
}
