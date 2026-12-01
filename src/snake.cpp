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

// returns the next position of the snake's head based on its current direction
Position get_next_head_position(Snake const& snake) {
    Position head = snake.body.front();
    switch (snake.direction) {
        case Direction::Up:
            head.y -= 1;
            break;
        case Direction::Down:
            head.y += 1;
            break;
        case Direction::Left:
            head.x -= 1;
            break;
        case Direction::Right:
            head.x += 1;
            break;
    }
    return head;
}

// moves the snake in its current direction, optionally growing it
void move_snake(Snake& snake, bool grow) {
    Position new_head = get_next_head_position(snake);
    snake.body.insert(snake.body.begin(), new_head);
    if (!grow) {
        snake.body.pop_back();
    }
}

// changes the direction of the snake
void change_direction(Snake& snake, Direction new_direction) {
    // Prevent the snake from reversing direction
    if ((snake.direction == Direction::Up && new_direction != Direction::Down) ||
        (snake.direction == Direction::Down && new_direction != Direction::Up) ||
        (snake.direction == Direction::Left && new_direction != Direction::Right) ||
        (snake.direction == Direction::Right && new_direction != Direction::Left)) {
        snake.direction = new_direction;
    }
}

// checks if the snake collides with itself
bool check_self_collision(Snake const& snake) {
    Position head = snake.body.front();
    for (size_t i = 1; i < snake.body.size(); ++i) {
        if (snake.body[i] == head) {
            return true;
        }
    }
    return false;
}
