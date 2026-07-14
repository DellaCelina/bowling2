#pragma once

#include <vector>

class Game {
public:
    Game();

    void roll(int pins);
    int score();

private:
    std::vector<int> rolls_;
};
