#include "Game.h"

Game::Game() {
}

void Game::roll(int pins) {
    rolls_.push_back(pins);
}

namespace {
    int rollAt(const std::vector<int>& rolls, int index) {
        if (index < 0 || index >= static_cast<int>(rolls.size())) {
            return 0;
        }
        return rolls[index];
    }
}

int Game::score() {
    int total = 0;
    int rollIndex = 0;
    for (int frame = 0; frame < 10; ++frame) {
        int first = rollAt(rolls_, rollIndex);
        if (first == 10) {
            total += 10 + rollAt(rolls_, rollIndex + 1) + rollAt(rolls_, rollIndex + 2);
            rollIndex += 1;
            continue;
        }
        int second = rollAt(rolls_, rollIndex + 1);
        total += first + second;
        if (first + second == 10) {
            total += rollAt(rolls_, rollIndex + 2);
        }
        rollIndex += 2;
    }
    return total;
}
