#pragma once

#include "solver.h"
#include <stack>
#include <iostream>

class DFSSolver : public Solver {
public:
    DFSSolver(Grid& grid, GridClosed& closed, Pos initial, Pos target,
              int lines, int cols, int snake_sz, const std::vector<Pos>& snake_body = {})
        : Solver(grid, closed, initial, target, lines, cols, snake_sz, snake_body) {}

    Solution solve() override {
        visited.clear();

        for (int y = 0; y < line_max; y++) {
            for (int x = 0; x < col_max; x++) {
                m_grid[y][x].previous = nullptr;
            }
        }

        std::stack<Cell*> stack;
        Cell* start = &m_grid[m_initial.y][m_initial.x];

        stack.push(start);
        visited.insert(m_initial);

        while (!stack.empty()) {
            Cell* current = stack.top();
            stack.pop();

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
                stack.push(neighbor);
            }
        }

        return Solution();
    }
};
