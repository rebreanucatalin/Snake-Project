#include "Display.hpp"

#include <iostream>
#include <string>
#include <terminal_ctrl.hpp>

void draw_game(const Board& board, const Snake& snake, Position food, const Modifier& mod, ModifierType active_effect, int effect_timer) {
    terminal_ctrl::set_cursor_position(1, 1);

    std::string screen;

    for (int y = 0; y < board.height; ++y) {
        for (int x = 0; x < board.width; ++x) {
            Position current;
            current.x = x;
            current.y = y;

            if (check_wall(board, current)) {
                screen += '#';
            } else if (current == snake.body[0]) {
                screen += 'O';
            } else if (is_on_snake(snake, current)) {
                screen += 'o';
            } else if (current == food) {
                screen += '.';
            } else if (mod.on_board && current == mod.pos) {
                screen += get_modifier_symbol(mod.type);
            } else {
                screen += ' ';
            }
        }
        screen += '\n';
    }

    screen += "Score: " + std::to_string(snake.score) + "   \n";

    if (active_effect == ModifierType::Freeze) {
        screen += "Effect: FREEZE (" + std::to_string(effect_timer) + ")  \n";
    } else if (active_effect == ModifierType::Slow) {
        screen += "Effect: SLOW (" + std::to_string(effect_timer) + ")    \n";
    } else if (active_effect == ModifierType::Ghost) {
        screen += "Effect: GHOST (" + std::to_string(effect_timer) + ")   \n";
    } else {
        screen += "Effect: None         \n";
    }

    screen += "F:Freeze S:Slow G:Ghost\n";
    screen += "Arrows:move ESC:quit\n";

    std::cout << screen << std::flush;
}
