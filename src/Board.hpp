#pragma once

#include <string>
#include <vector>

#include "Position.hpp"
#include "Snake.hpp"

struct Board {
    int width;
    int height;
    std::vector<std::string> grid;
};

void build_board(Board& board, int w, int h);
bool check_wall(const Board& board, Position pos);
Position spawn_food(const Board& board, const Snake& snake);
