#include "Modifier.hpp"

#include <cstdlib>

void spawn_modifier(Modifier& mod, const Board& board, const Snake& snake, Position food) {
    bool valid = false;

    while (!valid) {
        mod.pos.x = std::rand() % board.width;
        mod.pos.y = std::rand() % board.height;

        if (!check_wall(board, mod.pos) && !is_on_snake(snake, mod.pos) && !(mod.pos == food)) {
            valid = true;
        }
    }

    int r = std::rand() % 3;
    if (r == 0) {
        mod.type = ModifierType::Freeze;
    } else if (r == 1) {
        mod.type = ModifierType::Slow;
    } else {
        mod.type = ModifierType::Ghost;
    }

    mod.on_board = true;
}

char get_modifier_symbol(ModifierType type) {
    if (type == ModifierType::Freeze) return 'F';
    if (type == ModifierType::Slow)   return 'S';
    if (type == ModifierType::Ghost)  return 'G';
    return ' ';
}
