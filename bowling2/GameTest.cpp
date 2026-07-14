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

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
