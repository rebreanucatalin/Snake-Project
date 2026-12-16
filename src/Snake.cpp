#include "Snake.hpp"

void start_snake(Snake& snake, Position start_pos, int start_length) {
    snake.body.clear();
    snake.direction = Direction::Right;
    snake.score = 0;

    for (int i = 0; i < start_length; ++i) {
        Position part;
        part.x = start_pos.x - i;
        part.y = start_pos.y;
        snake.body.push_back(part);
    }
}

Position get_next_pos(const Snake& snake) {
    Position next = snake.body[0];

    if (snake.direction == Direction::Up) {
        next.y -= 1;
    } else if (snake.direction == Direction::Down) {
        next.y += 1;
    } else if (snake.direction == Direction::Left) {
        next.x -= 1;
    } else if (snake.direction == Direction::Right) {
        next.x += 1;
    }

    return next;
}

void turn_snake(Snake& snake, Direction new_dir) {
    if (snake.direction == Direction::Up && new_dir == Direction::Down) return;
    if (snake.direction == Direction::Down && new_dir == Direction::Up) return;
    if (snake.direction == Direction::Left && new_dir == Direction::Right) return;
    if (snake.direction == Direction::Right && new_dir == Direction::Left) return;

    snake.direction = new_dir;
}

void move_snake(Snake& snake, bool ate_food) {
    Position next = get_next_pos(snake);
    snake.body.insert(snake.body.begin(), next);

    if (!ate_food) {
        snake.body.pop_back();
    }
}

bool hit_itself(const Snake& snake) {
    Position head = snake.body[0];

    for (int i = 1; i < (int)snake.body.size(); ++i) {
        if (snake.body[i] == head) {
            return true;
        }
    }
    return false;
}

bool is_on_snake(const Snake& snake, Position pos) {
    for (Position part : snake.body) {
        if (part == pos) {
            return true;
        }
    }
    return false;
}
