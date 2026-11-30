#pragma once
#include "position.hpp"
#include <vector>

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

struct Snake {
    std::vector<Position> body {};
    Direction direction {Direction::Right};
    int score {0};
};

Snake create_snake(Position const& start_pos, int initial_length);

