#pragma once
#include "position.hpp"
#include <vector>

struct Board {
    int width {20};
    int height {20};
    std::vector<Position> internal_walls {};
};

Board create_board(int width, int height, int level);

bool is_wall(Position const& pos, Board const& board);