#include "Game.h"

Game::Game() {
}

void Game::roll(int pins) {
    rolls_.push_back(pins);
}

int Game::score() {
    int total = 0;
    int rollIndex = 0;
    for (int frame = 0; frame < 10; ++frame) {
        int first = rolls_[rollIndex];
        int second = rolls_[rollIndex + 1];
        total += first + second;
        if (first + second == 10) {
            total += rolls_[rollIndex + 2];
        }
        rollIndex += 2;
    }
    return total;
}
