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

Position get_next_head_position(Snake const& snake);

void move_snake(Snake& snake, bool grow);

void change_direction(Snake& snake, Direction new_direction);

bool check_self_collision(Snake const& snake);
