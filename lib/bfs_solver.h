#pragma once

#include "solver.h"
#include <queue>
#include <iostream>

class BFSSolver : public Solver {
public:
    BFSSolver(Grid& grid, GridClosed& closed, Pos initial, Pos target,
              int lines, int cols, int snake_sz, const std::vector<Pos>& snake_body = {})
        : Solver(grid, closed, initial, target, lines, cols, snake_sz, snake_body) {}

    Solution solve() override {
        visited.clear();

        for (int y = 0; y < line_max; y++) {
            for (int x = 0; x < col_max; x++) {
                m_grid[y][x].previous = nullptr;
            }
        }

        std::queue<Cell*> queue;
        Cell* start = &m_grid[m_initial.y][m_initial.x];

        queue.push(start);
        visited.insert(m_initial);

        while (!queue.empty()) {
            Cell* current = queue.front();
            queue.pop();

            if (current->pos.x == m_target.x && current->pos.y == m_target.y) {
                return build_solution(current);
            }

            std::vector<Pos> snake_body = get_snake_body(current);

            for (Cell* neighbor : get_adjacents(current->pos)) {
                if (visited.count(neighbor->pos)) {
                    continue;
                }

                if (collides_with_snake(neighbor->pos, snake_body)) {
                    continue;
                }

                visited.insert(neighbor->pos);
                neighbor->previous = current;
                queue.push(neighbor);
            }
        }

        return Solution();
    }
};
