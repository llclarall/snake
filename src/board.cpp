#include "board.hpp"

Board create_board(int width, int height, int level) {
    Board board {width, height, {}};

    if (level == 1) {
        return board; // no internal walls for level 1
    }

    if (level >= 2) {
        int top_wall_y = height / 4;
        int bottom_wall_y = (3 * height) / 4;

        for (int x = width / 4; x < (3 * width) / 4; ++x) {
            board.internal_walls.push_back({x, top_wall_y});
            board.internal_walls.push_back({x, bottom_wall_y});
        }
    }

    if (level == 3) {
        int left_wall_x = width / 5;
        int right_wall_x = (width * 4) / 5;

        for (int y = height / 3; y <= (height * 2) / 3; ++y) {
            if (y != height / 2 && y != (height / 2) - 1 && y != (height / 2) + 1) {
                board.internal_walls.push_back({left_wall_x, y});
                board.internal_walls.push_back({right_wall_x, y});
            }
        }
    }

    return board;
}


bool is_wall(Position const& pos, Board const& board) {
    if (pos.x < 0 || pos.x >= board.width ||
        pos.y < 0 || pos.y >= board.height ||
        pos.x == 0 || pos.x == board.width - 1 ||
        pos.y == 0 || pos.y == board.height - 1) {
        return true;
    }

    for (Position const& wall : board.internal_walls) {
        if (pos == wall) {
            return true;
        }
    }

    return false;
}

