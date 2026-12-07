#pragma once
#include "board.hpp"
#include "position.hpp" 
#include "snake.hpp" 

Position spawn_food(Board& board, const Snake& snake);

void draw(Board& board, const Snake& snake, const Position& food, int high_score);

Board show_start_menu();

int load_high_score();

void save_high_score(int score);