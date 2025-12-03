#pragma once

#include "./cell.h"
#include "./pos.h"
#include "array"
#include "queue"
#include "set"
#include "sstream"
#include "vector"
#include <iostream>
#include <string>
#include <vector>

constexpr std::size_t BOARD_SIZE = 100;

using Grid = std::array<std::array<Cell, BOARD_SIZE>, BOARD_SIZE>;
using GridClosed = std::array<std::array<bool, BOARD_SIZE>, BOARD_SIZE>;
using Solution = std::vector<Pos>;

class Room {
  public:
  Grid m_grid;
  GridClosed m_closed;
  Solution m_solution;
  Pos m_target;
  Pos m_initial;
  std::set<Pos> visited;
  int snaze_size = 2;
  int line_max{};
  int col_max{};
  unsigned short int lives = 5;
  unsigned short int lives_lost = 1;
  int score{};
  unsigned short int food_qtd = 8;
  unsigned short int food_eaten = 1;
  bool lose = false;

public:
  Room() = default;
  Room(Pos p_target, Pos p_initial, Grid p_grid, int p_line_max, int p_col_max)
      : m_target(p_target), m_grid(p_grid), m_initial(p_initial),
        line_max(p_line_max), col_max(p_col_max) {
    // mudanças para copiar somente o tamanho do room
    for (auto i{0}; i < line_max; i++) {
      for (auto k{0}; k < col_max; k++) {
        m_closed[i][k] = m_grid[i][k].closed;
      }
    }
  }

  std::string printSolution() {
    std::ostringstream result;
    for (auto cs : m_solution) {
      result << "(" << cs.x << "," << cs.y << ")";
    }

    result << "\n";

    for (auto y{0}; y < line_max; y++) {
      for (auto x{0}; x < col_max; x++) {
        auto is_closed = m_closed[y][x];
        std::string rp = is_closed ? "█" : " ";

        auto current_pos = Pos(x, y);

        for (auto cs : m_solution) {
          if (cs.x == current_pos.x && cs.y == current_pos.y) {
            rp = "0";
          }
        }

        result << rp;
      }

      if (y != BOARD_SIZE - 1) {
        result << "\n";
      }
    }

    return result.str();
  }

  std::string printGrid() {
    std::ostringstream result;
    for (auto i{0}; i < line_max; i++) {
      for (auto k{0}; k < col_max; k++) {
        auto is_closed = m_closed[i][k];
        std::string rp = is_closed ? "█" : " ";

        if (i == m_initial.y && k == m_initial.x)
          rp = "-";

        if (i == m_target.y && k == m_target.x)
          rp = "@";

        result << rp;
      }

      result << "\n";
    }

    return result.str();
  }

  void printGame(std::string room) {
    std::ostringstream result;
    std::cout << std::string(60, '-');
    
    if(lose){
      if(lives > 0){
        std::cout << ">>> Press <ENTER> to try again.\n";
        lives_lost++;
        lives--;
        lose = true;
      } else {
        std::cout << "Game over!\n";
        //TODO: organizar leitura do enter na animação
      }

    }else {
      std::cout << "\n";
    }
    //cabeçalho:
    std::cout << "Lives: ";
    for(int i = 0; i<lives;i++){
      std::cout << "❤ ";
    }
    for(int i = 0; i < lives_lost; i++){
      std::cout << "♡";
    }
    std::cout << " | ";
    std::cout << "Score: " << score << " | ";
    std::cout << "Food eaten: " << food_eaten << " of " << food_qtd;
    std::cout << "\n";
    std::cout << std::string(60, '-');
    std::cout << "\n\n";

    std::cout << room << "\n";

    std::cout << std::string(60, '-');
    std::cout << "\n\n"; 
  }

  std::vector<Cell *> get_adjacents(Pos position) {
    std::vector<Cell *> adjacents;

    // cima
    if (position.x + 1 < line_max) {
      if (!m_closed[position.y][position.x + 1]) {
        adjacents.push_back(&m_grid[position.y][position.x + 1]);
      }
    }
    // direita
    if (position.y + 1 < col_max) {
      if (!m_closed[position.y + 1][position.x]) {
        adjacents.push_back(&m_grid[position.y + 1][position.x]);
      }
    }
    // baixo
    if (position.y > 0) {
      if (!m_closed[position.y - 1][position.x]) {
        adjacents.push_back(&m_grid[position.y - 1][position.x]);
      }
    }

    // esquerda
    if (position.x > 0) {
      if (!m_closed[position.y][position.x - 1]) {
        adjacents.push_back(&m_grid[position.y][position.x - 1]);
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
  }

  void search_solution() {
    std::queue<Cell *> path;

    path.push(&m_grid[m_initial.y][m_initial.x]);
    visited.insert(m_initial);

    while (!path.empty()) {
      auto current = path.front();

      std::vector<Cell *> snake_body;
      snake_body.push_back(current);

      auto previous = current;
      for (auto i{0}; i < snaze_size - 1; i++) {
        previous = current->previous;
        if (previous != nullptr) {
          snake_body.push_back(previous);
        }
      }

      // print current snake body
      std::cout << "SNAKE BODY SIZE: " << snake_body.size() << "\n";
      std::ostringstream snake_oss;
      for (auto body : snake_body) {
        snake_oss << body->pos.str() << " ";
      }

      std::cout << "SNAKE BODY: " << snake_oss.str() << "\n";

      path.pop();

      if (current->pos.x == m_target.x && current->pos.y == m_target.y) {
        build_solution(current);
        return;
      }

      for (Cell *n : get_adjacents(current->pos)) {
        if (!visited.count(n->pos)) {
          visited.insert(n->pos);
          n->previous = current;
          path.push(n);
        }
      }
    }
  }
};
