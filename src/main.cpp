#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "game.hpp"
#include "board.hpp"
#include "position.hpp"
#include "snake.hpp"


int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    Board board {20, 15};
    
    Position start_pos {board.width / 2, board.height / 2};
    Snake snake = create_snake(start_pos, 3);
    Position food = spawn_food(board, snake);

    bool running {true};

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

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
            food = spawn_food(board, snake);
        }

        if (is_wall(snake.body[0], board) || check_self_collision(snake)) {
            running = false;
        }

        draw(board, snake, food);

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over !\n";
    std::cout << "Score final : " << snake.score << "\n";

    return 0;
}