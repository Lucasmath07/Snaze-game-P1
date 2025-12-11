#pragma once
#include "./pos.h"
/**
 * @brief Define a estrutura de uma célula do grid.
 *  Cada célula representa uma posição no tabuleiro, e guarda algumas informações
 *  como: se ela é uma parede e qual foi a célula anterior que levou até ela.
 */
struct Cell {
  Pos pos;
  bool closed;
  Cell *previous;

  Cell() : pos(0, 0), closed(false), previous(nullptr) {}

  Cell(Pos p_pos, bool p_closed, Cell *p_previous)
      : pos(p_pos), closed(p_closed), previous(p_previous) {};
};
