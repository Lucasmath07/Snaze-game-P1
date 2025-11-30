/**!
 *  This program implements the Snake simulation.
 *  @author Selan R. dos Santos
 */

// #include "simulation.h"
// using namespace sg;

#include <algorithm>
#include <array>
#include <codecvt>
#include <cstddef>
#include <iostream>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <vector>

constexpr std::size_t BOARD_SIZE = 8;

struct Pos {
  int x;
  int y;

  Pos(int p_x, int p_y) : x(p_x), y(p_y) {}

  bool operator<(const Pos &other) const {
    if (x != other.x)
      return x < other.x;
    return y < other.y;
  }
};

struct Cell {
  Pos pos;
  bool closed;
  Cell *previous;

  Cell() : pos(0, 0), closed(false), previous(nullptr) {}

  Cell(Pos p_pos, bool p_closed, Cell *p_previous)
      : pos(p_pos), closed(p_closed), previous(p_previous) {};
};

using Grid = std::array<std::array<Cell, BOARD_SIZE>, BOARD_SIZE>;
using GridClosed = std::array<std::array<bool, BOARD_SIZE>, BOARD_SIZE>;
using Solution = std::vector<Pos>;

class Room {
  Grid m_grid;
  GridClosed m_closed;
  Solution m_solution;
  Pos m_target;
  Pos m_initial;
  std::set<Pos> visited;

public:
  Room(Pos p_target, Pos p_initial, Grid p_grid)
      : m_target(p_target), m_grid(p_grid), m_initial(p_initial) {
    for (auto i{0}; i < BOARD_SIZE; i++) {
      for (auto k{0}; k < BOARD_SIZE; k++) {
        m_closed[i][k] = m_grid[i][k].closed;
      }
    }
  }

  std::string printSolution() {
    std::ostringstream result;
    for (auto i{0}; i < BOARD_SIZE; i++) {
      for (auto k{0}; k < BOARD_SIZE; k++) {
        auto is_closed = m_closed[i][k];
        char rp = is_closed ? '#' : '*';

        auto current_pos = Pos(i, k);

        for (auto cs : m_solution) {
          if (cs.x == current_pos.x && cs.y == current_pos.y) {
            rp = '0';
          }
        }

        result << rp;
      }

      if (i != BOARD_SIZE - 1) {
        result << "\n";
      }
    }

    return result.str();
  }

  std::string printGrid() {
    std::ostringstream result;
    for (auto i{0}; i < BOARD_SIZE; i++) {
      for (auto k{0}; k < BOARD_SIZE; k++) {
        auto is_closed = m_closed[i][k];
        char rp = is_closed ? '#' : '*';

        if (i == m_initial.x && k == m_initial.y)
          rp = '-';

        if (i == m_target.x && k == m_target.y)
          rp = '@';

        result << rp;
      }

      if (i != BOARD_SIZE - 1) {
        result << "\n";
      }
    }

    return result.str();
  }

  std::vector<Cell *> get_adjacents(Pos position) {
    std::vector<Cell *> adjacents;

    // direita
    if (position.y + 1 < BOARD_SIZE) {
      if (!m_closed[position.x][position.y + 1]) {
        adjacents.push_back(&m_grid[position.x][position.y + 1]);
      }
    }
    // baixo
    if (position.x + 1 < BOARD_SIZE) {
      if (!m_closed[position.x + 1][position.y]) {
        adjacents.push_back(&m_grid[position.x + 1][position.y]);
      }
    }
    // esquerda
    if (position.y - 1 < BOARD_SIZE) {
      if (!m_closed[position.x][position.y - 1]) {
        adjacents.push_back(&m_grid[position.x][position.y - 1]);
      }
    }
    // cima
    if (position.x - 1 < BOARD_SIZE) {
      if (!m_closed[position.x - 1][position.y]) {
        adjacents.push_back(&m_grid[position.x - 1][position.y]);
      }
    }
    return adjacents;
  }

  void build_solution(Cell *final_cell) {
    Cell *current = final_cell;

    while (current != nullptr) {
      m_solution.push_back(current->pos);
      current = current->previous;
    }

    // std::reverse(m_solution.begin(), m_solution.end());
    std::cout << m_solution.size() << "\n";
  }

  void search_solution() {
    std::queue<Cell *> path;
    // direita
    // baixo
    // esquerda
    // cima
    visited.insert(m_initial);
    std::vector<Cell *> adjacents =
        get_adjacents(m_initial); // pegando os adjacentes
                                  //
    for (auto i : adjacents) {
      i->previous = &m_grid[m_initial.x][m_initial.y];
      path.push(i);
      visited.insert(i->pos);
    }

    while (!path.empty()) {
      auto current = path.front();
      path.pop();

      if (current->pos.x == m_target.x && current->pos.y == m_target.y) {
        std::cout << "Achou solução!" << "\n";
        build_solution(current);
        break;
      }

      auto internal_adjacents = get_adjacents(current->pos);
      for (auto i : internal_adjacents) {
        if (!visited.count(i->pos)) {
          i->previous = current;
          path.push(i);
          visited.insert(i->pos);
        }
      }
    }
  }
};

Grid makeSnakingWallMap() {
  Grid grid;

  // Inicializa tudo vazio
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      grid[y][x] = Cell(Pos(x, y), false, nullptr);
    }
  }

  // ======= padrão da imagem ========
  // (pode ajustar os "steps" se quiser mais parecido ainda)

  int x = 1;

  // desce até quase a metade
  for (int y = 0; y <= 4; y++) {
    grid[y][x].closed = true;
  }

  // move para a direita
  x = 2;

  for (int y = 5; y <= 8; y++) {
    if (y < BOARD_SIZE)
      grid[y][x].closed = true;
  }

  // move para a direita
  x = 3;

  for (int y = 9; y <= 12; y++) {
    if (y < BOARD_SIZE)
      grid[y][x].closed = true;
  }

  // move para a direita
  x = 4;

  for (int y = 13; y < BOARD_SIZE; y++) {
    grid[y][x].closed = true;
  }

  return grid;
}

int main(int argc, char *argv[]) {
  Grid simulation_grid = makeSnakingWallMap();

  Pos target = {4, 2};
  Pos initial = {7, 7};
  Room room(target, initial, simulation_grid);

  std::cout << room.printGrid();

  std::cout
      << "Tentando encontrar uma solução do labirinto de Lucas Matheus! ...";

  room.search_solution();

  std::cout << room.printSolution();

  return 0;
}
