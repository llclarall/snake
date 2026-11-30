#pragma once
#include "position.hpp"

class Board {
    int width {20};
    int height {20};
};

bool is_wall(Position const& pos, Board const& board);