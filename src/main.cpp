#include <chrono>
#include <algorithm>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "game.hpp"
#include "board.hpp"
#include "position.hpp"
#include "snake.hpp"


int main() {
    constexpr int initial_length {3};
    constexpr auto initial_delay = std::chrono::milliseconds{200};
    constexpr auto minimum_delay = std::chrono::milliseconds{60};
    constexpr auto speedup_per_segment = std::chrono::milliseconds{5};

    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    Board board = show_start_menu();

    Position start_pos {board.width / 2, board.height / 2};
    Snake snake = create_snake(start_pos, initial_length);
    Position food = spawn_food(board, snake);

    bool running {true};

    int high_score = load_high_score();
    int previous_high_score = high_score;

    while (running) {

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            } else if (*key == terminal_ctrl::KeyCode::KEY_UP) {
                change_direction(snake, Direction::Up);
            } else if (*key == terminal_ctrl::KeyCode::KEY_DOWN) {
                change_direction(snake, Direction::Down);
            } else if (*key == terminal_ctrl::KeyCode::KEY_LEFT) {
                change_direction(snake, Direction::Left);
            } else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT) {
                change_direction(snake, Direction::Right);
            }
        }

        Position next_head = get_next_head_position(snake);
        bool will_eat = (next_head == food);

        move_snake(snake, will_eat);

        if (will_eat) {
            snake.score += 10;
            if (snake.score > high_score) {
                high_score = snake.score;
            }
            food = spawn_food(board, snake);
        }

        if (is_wall(snake.body[0], board) || check_self_collision(snake)) {
            running = false;
        }

        draw(board, snake, food, high_score);

        // adjusts the delay based on the snake's length to increase speed as it grows
        const int growth = static_cast<int>(snake.body.size()) - initial_length;
        const auto delay = std::max(minimum_delay, initial_delay - speedup_per_segment * growth);
        std::this_thread::sleep_for(delay);
    }


    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over !\n";
    std::cout << "Score final : " << snake.score << "\n";

    if (snake.score > previous_high_score) {
        std::cout << "Nouveau meilleur score !\n";
        save_high_score(snake.score);
    } else {
        std::cout << "Meilleur score : " << high_score << "\n";
    }

    return 0;
}