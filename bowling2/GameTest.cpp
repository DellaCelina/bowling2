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

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
