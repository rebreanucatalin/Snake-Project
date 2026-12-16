#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Board.hpp"
#include "Display.hpp"
#include "Position.hpp"
#include "Snake.hpp"

int ask_board_size() {
    int choice = 0;

    while (choice < 1 || choice > 3) {
        std::cout << "Welcome to the game Snake\n";
        std::cout << "Choose the size:\n";
        std::cout << "1. Small (15x15)\n";
        std::cout << "2. Medium (20x20)\n";
        std::cout << "3. Big (30x20)\n";
        std::cout << "Your choice : ";

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice < 1 || choice > 3) {
            std::cout << "Wrong chioce. Try again! \n";
        }
    }

    return choice;
}

int main() {
    std::srand(std::time(0));

    int size_choice = ask_board_size();
    int width = 20;
    int height = 20;

    if (size_choice == 1) {
        width = 15;
        height = 15;
    } else if (size_choice == 2) {
        width = 20;
        height = 20;
    } else if (size_choice == 3) {
        width = 30;
        height = 20;
    }

    Board board;
    build_board(board, width, height);

    Snake snake;
    Position start = {board.width / 2, board.height / 2};
    start_snake(snake, start, 3);

    Position food = spawn_food(board, snake);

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
                bool ate = (next == food);
                move_snake(snake, ate);

                if (hit_itself(snake)) {
                    running = false;
                } else if (ate) {
                    snake.score += 10;
                    food = spawn_food(board, snake);
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over! Final score : " << snake.score << "\n";
}
