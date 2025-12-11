#pragma once

#include <sstream>
#include <string>
/**
 * @brief Representa uma coordenada 2D (x, y) no grid.
 * * Utilizada para rastrear a posição da cobra, comida e paredes.
 */
struct Pos {
  int x;
  int y;
  Pos() : x(0), y(0) {}
  Pos(int p_x, int p_y) : x(p_x), y(p_y) {}

  std::string str() {
    std::ostringstream oss;
    oss << "(" << x << "," << y << ")";
    return oss.str();
  }

  bool operator==(const Pos &other) const {
    return x == other.x && y == other.y;
  }

  bool operator<(const Pos &other) const {
    if (x != other.x)
      return x < other.x;
    return y < other.y;
  }
};
