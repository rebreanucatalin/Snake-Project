#pragma once

#include "Board.hpp"
#include "Position.hpp"
#include "Snake.hpp"

enum class ModifierType {
    None,
    Freeze,
    Slow,
    Ghost
};

struct Modifier {
    Position pos;
    ModifierType type;
    bool on_board;
};

void spawn_modifier(Modifier& mod, const Board& board, const Snake& snake, Position food);
char get_modifier_symbol(ModifierType type);
