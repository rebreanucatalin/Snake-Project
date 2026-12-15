#pragma once

#include <vector>

#include "Position.hpp"

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

struct Snake {
    std::vector<Position> body;
    Direction direction;
    int score;
};

void start_snake(Snake& snake, Position start_pos, int start_length);
Position get_next_pos(const Snake& snake);
void turn_snake(Snake& snake, Direction new_dir);
void move_snake(Snake& snake, bool ate_food);
bool hit_itself(const Snake& snake);
bool is_on_snake(const Snake& snake, Position pos);
