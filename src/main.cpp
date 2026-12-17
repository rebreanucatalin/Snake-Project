#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Board.hpp"
#include "Display.hpp"
#include "Modifier.hpp"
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
            std::cout << "Wrong choice. Try again! \n";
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

    Modifier mod;
    mod.on_board = false;
    mod.type = ModifierType::None;

    ModifierType active_effect = ModifierType::None;
    int effect_timer = 0;
    int spawn_counter = 0;

    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);
    terminal_ctrl::clear_screen();

    bool running = true;

    while (running) {
        draw_game(board, snake, food, mod, active_effect, effect_timer);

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
            if (!mod.on_board && active_effect == ModifierType::None) {
                spawn_counter += 1;
                if (spawn_counter >= 35) {
                    spawn_modifier(mod, board, snake, food);
                    spawn_counter = 0;
                }
            }

            Position next = get_next_pos(snake);
            bool is_ghost = (active_effect == ModifierType::Ghost);

            if (is_ghost) {
                if (next.x <= 0) next.x = board.width - 2;
                else if (next.x >= board.width - 1) next.x = 1;

                if (next.y <= 0) next.y = board.height - 2;
                else if (next.y >= board.height - 1) next.y = 1;
            }

            if (!is_ghost && check_wall(board, next)) {
                running = false;
            } else {
                bool ate_food = (next == food);
                bool should_grow = ate_food && (active_effect != ModifierType::Freeze);

                snake.body.insert(snake.body.begin(), next);
                if (!should_grow) {
                    snake.body.pop_back();
                }

                if (!is_ghost && hit_itself(snake)) {
                    running = false;
                } else {
                    if (ate_food) {
                        snake.score += 10;
                        food = spawn_food(board, snake);
                    }

                    if (mod.on_board && next == mod.pos) {
                        active_effect = mod.type;
                        effect_timer = 40;
                        mod.on_board = false;
                    }
                }
            }

            if (effect_timer > 0) {
                effect_timer -= 1;
                if (effect_timer == 0) {
                    active_effect = ModifierType::None;
                }
            }
        }

        int delay = 150;
        if (active_effect == ModifierType::Slow) {
            delay = 260;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    std::cout << "Game Over! Final score : " << snake.score << "\n";
}
