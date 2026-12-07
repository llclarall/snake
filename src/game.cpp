#include "game.hpp"
#include <iostream>
#include <random>
#include <limits>
#include <terminal_ctrl.hpp>
#include <fstream>

bool is_on_snake(const Position& pos, const Snake& snake) {
    for (const auto& segment : snake.body) {
        if (segment == pos) {
            return true;
        }
    }
    return false;
}

Position spawn_food(Board& board, const Snake& snake) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> x_dist(0, board.width - 1);
    std::uniform_int_distribution<> y_dist(0, board.height - 1);

    Position food_pos;
    do {
        food_pos.x = x_dist(gen);
        food_pos.y = y_dist(gen);
    } while (is_on_snake(food_pos, snake) || is_wall(food_pos, board));

    return food_pos;
}

void draw(Board& board, const Snake& snake, const Position& food, int high_score) {
    // Clear the terminal
    std::cout << "\033[2J\033[1;1H";
    std::cout << "Score : " << snake.score << "  |  Meilleur score : " << high_score << "\n";

    for (int y = 0; y < board.height; ++y) {
        for (int x = 0; x < board.width; ++x) {
            Position pos{x, y};
            if (pos == snake.body[0]) {
                std::cout << "O"; // Snake head
            } else if (is_on_snake(pos, snake)) {
                std::cout << "o"; // Snake body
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

Board show_start_menu() {
    int size_choice {0};
    std::cout << "=== SNAKE ===\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n";

    // loop until a valid size choice is made
    while (true) {
        std::cout << "Votre choix : ";
        if (std::cin >> size_choice && size_choice >= 1 && size_choice <= 3) {
            break; 
        }
        std::cin.clear(); 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Vide le clavier
        std::cout << "Choix invalide. Reessayez.\n";
    }

    int width {20};
    int height {20};
    if (size_choice == 1) {
        width = 15;
        height = 15;
    } else if (size_choice == 2) {
        width = 20;
        height = 20;
    } else {
        width = 30;
        height = 20;
    }

    // loop until a valid level choice is made
    int level_choice {0};
    std::cout << "=== NIVEAU ===\n";
    std::cout << "1. Facile\n";
    std::cout << "2. Moyen\n";
    std::cout << "3. Difficile\n";

    while (true) {
        std::cout << "Votre choix : ";
        if (std::cin >> level_choice && level_choice >= 1 && level_choice <= 3) {
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Choix invalide. Reessayez.\n";
    }

    return create_board(width, height, level_choice); // creates a board with the chosen level
}

int load_high_score() {
    std::ifstream file("high_score.txt");
    int high_score = 0;
    if (file.is_open()) {
        file >> high_score;
        file.close();
    }
    return high_score;
}

void save_high_score(int score) {
    std::ofstream file("high_score.txt");
    if (file.is_open()) {
        file << score;
        file.close();
    }
}