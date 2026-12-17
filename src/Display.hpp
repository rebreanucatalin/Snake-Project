#pragma once

#include "Board.hpp"
#include "Modifier.hpp"
#include "Position.hpp"
#include "Snake.hpp"

void draw_game(const Board& board, const Snake& snake, Position food, const Modifier& mod, ModifierType active_effect, int effect_timer);
