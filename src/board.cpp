#include "board.hpp"

bool is_wall(Position const& pos, Board const& board) {
    return pos.x < 0 || pos.x >= board.width - 1 || pos.y < 0 || pos.y >= board.height - 1;
}

