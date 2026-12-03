#pragma once
#include "board.hpp"
#include "position.hpp" 
#include "snake.hpp" 

Position spawn_food(Board& board, const Snake& snake);

void draw(Board& board, const Snake& snake, const Position& food);

Board show_start_menu();