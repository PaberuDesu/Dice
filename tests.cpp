#include "Dice.h"
#include <gtest/gtest.h>

TEST(Dice, MixedGroups) {
    auto groups = parseDice("2d6+2,3d10-3");
    ASSERT_EQ(groups.size(), 2u);
    EXPECT_EQ(groups[0].count, 2);
    EXPECT_EQ(groups[0].sides, 6);
    EXPECT_EQ(groups[0].modifier, 2);
    EXPECT_EQ(groups[1].count, 3);
    EXPECT_EQ(groups[1].sides, 10);
    EXPECT_EQ(groups[1].modifier, -3);
}

TEST(Dice, RoundTrip) {
    for (auto text : {"2d6+2,3d10", "1d10-7", "1d6,2d8+1,4d10-9", "1d1-2147483648"})
        EXPECT_EQ(formatDice(parseDice(text)), text);
    EXPECT_EQ(formatDice(parseDice("02d06+0")), "2d6");
}

TEST(Dice, ModifierOncePerGroup) {
    EXPECT_EQ(dice("2d1+2,3d1-9"), -2);
    EXPECT_EQ(dice(Specification{{3, 1, 4}}), 7);
}

TEST(Dice, InvalidText) {
    for (auto text : {"", "d6", "0d6", "-1d6", "1d", "1d0", "1d-6", "1d6,",
                      "1d6+", "2d6--1", "1d6+-1", "1d6++1", "1d6x", "1d6 2d8",
                      "2d6,,3d10", "1d6+2147483648"})
        EXPECT_THROW(parseDice(text), std::invalid_argument) << text;
}

TEST(Dice, InvalidStructure) {
    EXPECT_THROW(dice(Specification{}), std::invalid_argument);
    EXPECT_THROW(dice(Specification{{2, 0}}), std::invalid_argument);
}

TEST(Dice, Overflow) {
    EXPECT_THROW(parseDice("2d2147483647"), std::overflow_error);
    EXPECT_THROW(parseDice("1d2147483647,1d1"), std::overflow_error);
    EXPECT_THROW(parseDice("1d1-2147483648,1d1-3"), std::overflow_error);
}

TEST(Dice, SameSequenceAndRange) {
    std::mt19937 rng(37), reference(37);
    std::uniform_int_distribution<int> d6(1, 6), d10(1, 10);
    const auto groups = parseDice("2d6+2,3d10");
    for (int i = 0; i < 1000; ++i) {
        int expected = 2;
        for (int j = 0; j < 2; ++j) expected += d6(reference);
        for (int j = 0; j < 3; ++j) expected += d10(reference);
        int actual = dice(groups, rng);
        ASSERT_EQ(actual, expected);
        ASSERT_GE(actual, 7);
        ASSERT_LE(actual, 44);
    }
}
