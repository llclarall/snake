#include "snake.hpp"

// creates a new snake with the specified starting position and initial length
Snake create_snake(Position const& start_pos, int initial_length) {
    Snake snake;
    snake.body.push_back(start_pos);
    for (int i = 1; i < initial_length; ++i) {
        Position new_segment = {start_pos.x - i, start_pos.y};
        snake.body.push_back(new_segment);
    }
    return snake;
}

