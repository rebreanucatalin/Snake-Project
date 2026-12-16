#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Board.hpp"
#include "Display.hpp"
#include "Position.hpp"
#include "Snake.hpp"

int main() {
    Board board;
    build_board(board, 20, 15);

    Snake snake;
    Position start = {board.width / 2, board.height / 2};
    start_snake(snake, start, 3);

    Position food = {5, 5};

    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);
    terminal_ctrl::clear_screen();

    bool running = true;

    while (running) {
        draw_game(board, snake, food);

        while (auto key = terminal_ctrl::get_key_non_blocking()) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
            if (*key == terminal_ctrl::KeyCode::KEY_UP) {
                turn_snake(snake, Direction::Up);
            }
            if (*key == terminal_ctrl::KeyCode::KEY_DOWN) {
                turn_snake(snake, Direction::Down);
            }
            if (*key == terminal_ctrl::KeyCode::KEY_LEFT) {
                turn_snake(snake, Direction::Left);
            }
            if (*key == terminal_ctrl::KeyCode::KEY_RIGHT) {
                turn_snake(snake, Direction::Right);
            }
        }

        if (running) {
            Position next = get_next_pos(snake);

            if (check_wall(board, next)) {
                running = false;
            } else {
                move_snake(snake, false);

                if (hit_itself(snake)) {
                    running = false;
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over! Score: " << snake.score << "\n";
}
