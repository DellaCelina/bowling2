#include "Game.h"

Game::Game() {
}

void Game::roll(int pins) {
    rolls_.push_back(pins);
}

int Game::score() {
    int total = 0;
    for (int pins : rolls_) {
        total += pins;
    }
    return total;
}
