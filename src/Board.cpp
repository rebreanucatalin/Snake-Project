#include "Board.hpp"

void build_board(Board& board, int w, int h) {
    board.width = w;
    board.height = h;
    board.grid.clear();

    for (int y = 0; y < h; ++y) {
        std::string row(w, ' ');
        for (int x = 0; x < w; ++x) {
            if (y == 0 || y == h - 1 || x == 0 || x == w - 1) {
                row[x] = '#';
            }
        }
        board.grid.push_back(row);
    }
}

bool check_wall(const Board& board, Position pos) {
    if (pos.x < 0 || pos.x >= board.width || pos.y < 0 || pos.y >= board.height) {
        return true;
    }
    return board.grid[pos.y][pos.x] == '#';
}
