// [wcw fix] Unit tests for the host-to-N64 input rules (recompinput/src/input_rules, aki-roadmap#305). Built and run as
// part of every recompui build (RECOMPUI_WCW_TESTS); a failure fails the build.

#include "recompinput/input_rules.h"

#include <vector>

#include "wcw_test.h"

using namespace recompinput::input_rules;

// Feeds a run of axis values through the rule, as the game's reads would, and counts the presses it sees.
static int count_presses(const std::vector<float> &values) {
    bool down = false;
    int presses = 0;
    for (float v : values) {
        const bool now = analog_as_digital(down, v);
        if (now && !down) {
            presses++;
        }
        down = now;
    }
    return presses;
}

TEST_CASE("input: a stick press goes down at the press threshold and up below the release threshold") {
    CHECK(!analog_as_digital(false, 0.0f));
    CHECK(!analog_as_digital(false, 0.49f));
    CHECK(analog_as_digital(false, 0.5f));
    CHECK(analog_as_digital(true, 0.49f));
    CHECK(analog_as_digital(true, analog_release_threshold));
    CHECK(!analog_as_digital(true, 0.34f));
    CHECK(!analog_as_digital(true, 0.0f));
    CHECK(analog_release_threshold < analog_press_threshold);
}

TEST_CASE("input: a stick wobbling around the threshold is one press, not several") {
    // Regression for #305: a push that settles near 0.5 (or wobbles back through it on release) was press, release,
    // press with the old single threshold.
    CHECK_EQ(count_presses({ 0.0f, 0.3f, 0.52f, 0.47f, 0.53f, 0.48f, 0.51f, 0.2f, 0.0f }), 1);
    CHECK_EQ(count_presses({ 0.0f, 1.0f, 1.0f, 0.45f, 0.55f, 0.4f, 0.0f }), 1);
}

TEST_CASE("input: separate pushes still count") {
    CHECK_EQ(count_presses({ 0.0f, 1.0f, 0.0f, 1.0f, 0.1f, 0.9f, 0.0f }), 3);
    // Coming back only to 0.3 is a release, so a second push from there is a second press.
    CHECK_EQ(count_presses({ 0.0f, 0.8f, 0.3f, 0.8f, 0.0f }), 2);
}

// --- Player slots for connected pads (aki-roadmap#304) ---

static SlotView pad_slot() { return SlotView{ true, false, 0 }; }
static SlotView left_slot(uint64_t by) { return SlotView{ false, false, by }; }
static SlotView keyboard_slot() { return SlotView{ false, true, 0 }; }

TEST_CASE("slots: a new pad joins as the next player while there is room") {
    CHECK_EQ(slot_for_connected_pad({}, 4, 11), slot_append);
    CHECK_EQ(slot_for_connected_pad({ pad_slot() }, 4, 11), slot_append);
    CHECK_EQ(slot_for_connected_pad({ pad_slot(), pad_slot(), pad_slot(), pad_slot() }, 4, 11), slot_none);
    CHECK_EQ(slot_for_connected_pad({ pad_slot() }, 1, 11), slot_none);
}

TEST_CASE("slots: two pads that drop out together come back to their own players") {
    // Regression for #304: player 2's pad reconnected first and took player 1 (ch0 carried pad 2's presses).
    const std::vector<SlotView> both_left = { left_slot(11), left_slot(22) };
    CHECK_EQ(slot_for_connected_pad(both_left, 4, 22), 1);
    CHECK_EQ(slot_for_connected_pad({ left_slot(11), pad_slot() }, 4, 11), 0);
    CHECK_EQ(slot_for_connected_pad(both_left, 4, 11), 0);
}

TEST_CASE("slots: a pad that left takes its slot back over an earlier empty one") {
    CHECK_EQ(slot_for_connected_pad({ pad_slot(), left_slot(11), left_slot(33) }, 4, 33), 2);
}

TEST_CASE("slots: a different pad takes the first empty slot, so a player who swaps pads keeps their player") {
    // One player, pad unplugged, another pad picked up: it must drive player 1, not join as player 2.
    CHECK_EQ(slot_for_connected_pad({ left_slot(11) }, 4, 99), 0);
    CHECK_EQ(slot_for_connected_pad({ pad_slot(), left_slot(11), left_slot(22) }, 4, 99), 1);
}

TEST_CASE("slots: two identical pads (same key) fall back to the first empty slot") {
    CHECK_EQ(slot_for_connected_pad({ left_slot(11), left_slot(11) }, 4, 11), 0);
}

TEST_CASE("slots: an unknown pad (key 0) never matches a slot left by an unknown pad") {
    CHECK_EQ(slot_for_connected_pad({ pad_slot(), left_slot(0), left_slot(0) }, 4, 0), 1);
    CHECK_EQ(slot_for_connected_pad({ left_slot(55), left_slot(0) }, 4, 0), 0);
}

TEST_CASE("slots: a keyboard player's slot is never given to a pad") {
    CHECK_EQ(slot_for_connected_pad({ keyboard_slot() }, 4, 11), slot_append);
    CHECK_EQ(slot_for_connected_pad({ keyboard_slot(), left_slot(11) }, 4, 11), 1);
    CHECK_EQ(slot_for_connected_pad({ keyboard_slot() }, 1, 11), slot_none);
}
