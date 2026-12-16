#include "Display.hpp"

#include <iostream>
#include <string>
#include <terminal_ctrl.hpp>

void draw_game(const Board& board, const Snake& snake, Position food) {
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
            } else {
                screen += ' ';
            }
        }
        screen += '\n';
    }

    screen += "Score: " + std::to_string(snake.score) + "   \n";
    screen += "Arrows: move | ESC: quit\n";

    std::cout << screen << std::flush;
}
