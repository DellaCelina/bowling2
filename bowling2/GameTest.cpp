#include "gtest/gtest.h"
#include "Game.h"

TEST(GameTest, AllGutterBallsScoresZero) {
    Game game;
    for (int i = 0; i < 20; ++i) {
        game.roll(0);
    }
    EXPECT_EQ(0, game.score());
}

TEST(GameTest, AllOnesScoresTwenty) {
    Game game;
    for (int i = 0; i < 20; ++i) {
        game.roll(1);
    }
    EXPECT_EQ(20, game.score());
}

TEST(GameTest, OneSpareAddsNextRollAsBonus) {
    Game game;
    game.roll(5);
    game.roll(5);  // frame 1: spare
    game.roll(3);
    game.roll(0);  // frame 2: 3 + 0
    for (int i = 0; i < 16; ++i) {
        game.roll(0);  // frames 3-10: all gutter
    }
    EXPECT_EQ(16, game.score());
}

TEST(GameTest, OneStrikeAddsNextTwoRollsAsBonus) {
    Game game;
    game.roll(10);  // frame 1: strike (only 1 roll)
    game.roll(3);
    game.roll(4);   // frame 2: 3 + 4
    for (int i = 0; i < 16; ++i) {
        game.roll(0);  // frames 3-10: all gutter
    }
    EXPECT_EQ(24, game.score());
}

TEST(GameTest, PerfectGameScoresThreeHundred) {
    Game game;
    for (int i = 0; i < 12; ++i) {
        game.roll(10);  // 12 strikes: 10 frames + 2 bonus rolls in the 10th
    }
    EXPECT_EQ(300, game.score());
}

// Varied, non-uniform open frame totals: distinct frames use different
// pin counts (not the same pair repeated), confirming the scoring
// correctly sums each frame's own varied total rather than assuming a
// single uniform per-frame value as the earlier all-gutter/all-ones
// tests do.
TEST(GameTest, OpenFramesWithVariedNonUniformTotalsSumCorrectly) {
    Game game;
    // Frame 1: 3+4=7
    game.roll(3);
    game.roll(4);
    // Frame 2: 6+2=8
    game.roll(6);
    game.roll(2);
    // Frame 3: 7+1=8
    game.roll(7);
    game.roll(1);
    // Frame 4: 2+6=8 (reordering of frame 2's pair to confirm order-sensitivity is irrelevant)
    game.roll(2);
    game.roll(6);
    // Frame 5: 4+3=7
    game.roll(4);
    game.roll(3);
    for (int i = 0; i < 10; ++i) {
        game.roll(0);  // frames 6-10: all gutter
    }

    // Expected = flat sum of all 20 rolls = 7 + 8 + 8 + 8 + 7 = 38
    EXPECT_EQ(38, game.score());
}

// Zero-first-roll frame: confirms a frame that opens with a 0 pin roll
// still sums correctly with its non-zero second roll, rather than being
// treated as an empty/skipped frame or misaligning the roll index for
// subsequent frames.
TEST(GameTest, OpenFrameWithZeroFirstRollSumsBothRolls) {
    Game game;
    // Frame 1: 0+7=7 (zero-first roll must still be summed, not skipped)
    game.roll(0);
    game.roll(7);
    for (int i = 0; i < 18; ++i) {
        game.roll(0);  // frames 2-10: all gutter
    }

    // Expected = flat sum of all 20 rolls = 7
    EXPECT_EQ(7, game.score());
}

// Frames summing to exactly 9, the value immediately below the
// spare/strike boundary of 10: confirms no accidental spare bonus is
// triggered when a frame's two rolls sum to 9 rather than 10, across
// different pin splits (0+9, 5+4, 1+8).
TEST(GameTest, OpenFramesSummingToNineDoNotTriggerSpareBonus) {
    Game game;
    // Frame 1: 0+9=9 (boundary: sums to 9, must NOT trigger spare bonus)
    game.roll(0);
    game.roll(9);
    // Frame 2: 5+4=9 (boundary case again, different pin split)
    game.roll(5);
    game.roll(4);
    // Frame 3: 1+8=9 (boundary case again, different pin split)
    game.roll(1);
    game.roll(8);
    for (int i = 0; i < 14; ++i) {
        game.roll(0);  // frames 4-10: all gutter
    }

    // Expected = flat sum of all 20 rolls = 9 + 9 + 9 = 27
    EXPECT_EQ(27, game.score());
}

// A general, realistic full game of varied non-uniform open frames
// (no pair repeated across all 10 frames), confirming the frame cursor
// advances by exactly 2 for every open frame regardless of the specific
// values rolled, across an entire 20-roll game.
TEST(GameTest, MixedOpenFramesFullGameSumsAllRolls) {
    Game game;
    // Frame 1: 3+4=7
    game.roll(3);
    game.roll(4);
    // Frame 2: 6+2=8
    game.roll(6);
    game.roll(2);
    // Frame 3: 0+9=9 (boundary: sums to 9, must NOT trigger spare bonus)
    game.roll(0);
    game.roll(9);
    // Frame 4: 0+7=7 (zero-first roll must still be summed, not skipped)
    game.roll(0);
    game.roll(7);
    // Frame 5: 5+4=9 (boundary case again, different pin split)
    game.roll(5);
    game.roll(4);
    // Frame 6: 7+1=8
    game.roll(7);
    game.roll(1);
    // Frame 7: 2+6=8
    game.roll(2);
    game.roll(6);
    // Frame 8: 4+3=7
    game.roll(4);
    game.roll(3);
    // Frame 9: 1+8=9 (boundary case again)
    game.roll(1);
    game.roll(8);
    // Frame 10: 3+5=8 (open 10th frame, exactly 2 rolls, no bonus)
    game.roll(3);
    game.roll(5);

    // Expected = flat sum of all 20 rolls (no spares/strikes present):
    // 7 + 8 + 9 + 7 + 9 + 8 + 8 + 7 + 9 + 8 = 80
    EXPECT_EQ(80, game.score());
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
