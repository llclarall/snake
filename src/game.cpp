#include "game.hpp"
#include <iostream>
#include <random>
#include <limits>
#include <terminal_ctrl.hpp>

bool is_on_snake(const Position& pos, const Snake& snake) {
    for (const auto& segment : snake.segments()) {
        if (segment == pos) {
            return true;
        }
    }
    return false;
}

Position spawn_food(Board& board, const Snake& snake) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> x_dist(0, board.width() - 1);
    std::uniform_int_distribution<> y_dist(0, board.height() - 1);

    Position food_pos;
    do {
        food_pos.x = x_dist(gen);
        food_pos.y = y_dist(gen);
    } while (is_on_snake(food_pos, snake));

    return food_pos;
}

void draw(Board& board, const Snake& snake, const Position& food) {
    // Clear the terminal
    std::cout << "\033[2J\033[1;1H";

    for (int y = 0; y < board.height(); ++y) {
        for (int x = 0; x < board.width(); ++x) {
            Position pos{x, y};
            if (is_on_snake(pos, snake)) {
                std::cout << "O"; // Snake body
            } else if (pos == food) {
                std::cout << "*"; // Food
            } else if (is_wall(pos, board)) {
                std::cout << "#"; // Wall
            } else {
                std::cout << " "; // Empty space
            }
        }
        std::cout << "\n";
    }
}