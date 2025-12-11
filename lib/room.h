#pragma once

#include "./cell.h"
#include "./pos.h"
#include "./solver.h"
#include "./bfs_solver.h"
#include "./dfs_solver.h"
#include "array"
#include "queue"
#include "set"
#include "sstream"
#include "vector"
#include <iostream>
#include <string>
#include <vector>
#include <memory>

/**
 * @brief Representa um nível (sala) individual do jogo.
 * * Contém o grid, a posição da cobra, estatísticas (score, vidas)
 * e o solver (algoritmo) escolhido para este nível.
 */
class Room {
  public:
  Grid m_grid;
  GridClosed m_closed;
  Solution m_solution;
  Pos m_target;
  Pos m_initial;
  Pos m_current_head; 
  std::set<Pos> visited;
  std::vector<Pos> snake_body; 
  int snaze_size = 2;
  int line_max{};
  int col_max{};
  unsigned short int lives{};
  unsigned short int lives_lost{};
  int score{};
  unsigned short int food_qtd{};
  unsigned short int food_default{};
  unsigned short int food_eaten{};
  bool lose = false;
  size_t current_step = 0; 
  std::shared_ptr<Solver> solver; 

public:
  Room() = default;
  Room(Pos p_target, Pos p_initial, Grid p_grid, int p_line_max, int p_col_max)
      : m_grid(p_grid), m_target(p_target), m_initial(p_initial),
        m_current_head(p_initial), line_max(p_line_max), col_max(p_col_max) {
    
    for (auto i{0}; i < line_max; i++) {
      for (auto k{0}; k < col_max; k++) {
        m_closed[i][k] = m_grid[i][k].closed;
      }
    }
    
    snake_body.push_back(p_initial);
    
    set_solver("BFS");
  }

  void set_solver(const std::string& algorithm_name) {
    if (algorithm_name == "DFS") {
      solver = std::make_shared<DFSSolver>(
          m_grid, m_closed, m_initial, m_target, line_max, col_max, snaze_size, snake_body);
    } else {
      
      solver = std::make_shared<BFSSolver>(
          m_grid, m_closed, m_initial, m_target, line_max, col_max, snaze_size, snake_body);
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

    
    
    std::vector<Pos> display_body = snake_body;
    if (display_body.empty()) {
      display_body.push_back(m_initial);
    }

    for (auto i{0}; i < line_max; i++) {
      for (auto k{0}; k < col_max; k++) {
        auto is_closed = m_closed[i][k];
        std::string rp = is_closed ? "█" : " ";

        Pos current_pos(k, i);
        std::string color_body = "\033[32m";
        std::string color_head = "\033[31m";
        std::string color_reset = "\033[0m";
        
        bool is_snake = false;
        for (size_t idx = 0; idx < display_body.size(); idx++) {
          if (display_body[idx].x == k && display_body[idx].y == i) {
            if (idx == 0) {
              rp = color_head + "O" + color_reset; 
            } else {
              rp = color_body + "o" + color_reset; 
            }
            is_snake = true;
            break;
          }
        }

        if (!is_snake) {
          
          if (current_step == 0 && i == m_initial.y && k == m_initial.x)
            rp = "O";

          
          if (i == m_target.y && k == m_target.x)
            rp = "@";
        }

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
      }

    }else {
      std::cout << "\n";
    }
    std::cout << "Lives: ";
    std::string color_heart = "\033[31m";
    for(int i = 0; i<lives;i++){
      std::cout << color_heart + "❤ " + "\033[0m";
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

/**
  * @brief Executa o algoritmo de busca configurado (BFS ou DFS).
  * Se encontrar um caminho, preenche m_solution.
  * Se falhar, define a flag 'lose' como verdadeira.
  */
  void search_solution() {
    if (!solver) {
      std::cerr << "Error: No solver configured!\n";
      return;
    }

    
    solver = std::make_shared<BFSSolver>(
        m_grid, m_closed, m_initial, m_target, line_max, col_max, snaze_size, snake_body);

    m_solution = solver->solve();
    current_step = 0; 

    if (m_solution.empty()) {
      
      std::cout << "No solution found! Snake loses a life.\n";
      lose = true;
    }
  }

  bool advance_animation() {
    if (current_step < m_solution.size()) {
      current_step++;
      m_current_head = m_solution[current_step - 1];

      
      snake_body.insert(snake_body.begin(), m_current_head);

      
      bool ate_food = (m_current_head.x == m_target.x && m_current_head.y == m_target.y);

      if (ate_food) {
        food_eaten++;
        score += 10;
        snaze_size++; 
        
      } else {
        
        if (snake_body.size() > static_cast<size_t>(snaze_size)) {
          snake_body.pop_back();
        }
      }

      if (ate_food) {
        return false; 
      }
      return true; 
    }
    return false; 
  }

  void reset() {
    current_step = 0;
    m_current_head = m_initial;
    m_solution.clear();
    visited.clear();

    
    
    if (snake_body.size() > static_cast<size_t>(snaze_size)) {
      snake_body.resize(snaze_size);
    }

    
    for (int y = 0; y < line_max; y++) {
      for (int x = 0; x < col_max; x++) {
        m_grid[y][x].previous = nullptr;
      }
    }
  }

  bool is_level_complete() {
    return food_eaten >= food_qtd;
  }
};
