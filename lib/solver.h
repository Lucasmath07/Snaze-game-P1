#pragma once

#include "./cell.h"
#include "./pos.h"
#include <vector>
#include <array>
#include <set>
#include <algorithm>

constexpr std::size_t BOARD_SIZE = 100;

using Grid = std::array<std::array<Cell, BOARD_SIZE>, BOARD_SIZE>;
using GridClosed = std::array<std::array<bool, BOARD_SIZE>, BOARD_SIZE>;
using Solution = std::vector<Pos>;

/**
 * @brief Classe base para algoritmos de busca de caminho.
 * Define métodos utilitários (como verificar colisão
 * e recuperar adjacentes) para qualquer solver.
 */
class Solver {
protected:
    Grid& m_grid;
    GridClosed& m_closed;
    Pos m_initial;
    Pos m_target;
    int line_max;
    int col_max;
    int snake_size;
    std::set<Pos> visited;
    std::vector<Pos> initial_snake_body;

public:
    Solver(Grid& grid, GridClosed& closed, Pos initial, Pos target,
           int lines, int cols, int snake_sz, const std::vector<Pos>& snake_body = {})
        : m_grid(grid), m_closed(closed), m_initial(initial),
          m_target(target), line_max(lines), col_max(cols),
          snake_size(snake_sz), initial_snake_body(snake_body) {}

    virtual ~Solver() = default;

    virtual Solution solve() = 0;
    /**
     * @brief Obtém as células vizinhas válidas e acessíveis.
     * Verifica os 4 vizinhos (Cima, Baixo, Esquerda, Direita), checando limites do mapa
     * e se a célula é uma parede.
     * @param position A posição central.
     * @return std::vector<Cell*> Lista de ponteiros para as células vizinhas válidas.
     */
    std::vector<Cell*> get_adjacents(Pos position) {
        std::vector<Cell*> adjacents;

        if (position.x + 1 < col_max) {
            if (!m_closed[position.y][position.x + 1]) {
                adjacents.push_back(&m_grid[position.y][position.x + 1]);
            }
        }
        if (position.y + 1 < line_max) {
            if (!m_closed[position.y + 1][position.x]) {
                adjacents.push_back(&m_grid[position.y + 1][position.x]);
            }
        }
        if (position.x > 0) {
            if (!m_closed[position.y][position.x - 1]) {
                adjacents.push_back(&m_grid[position.y][position.x - 1]);
            }
        }
        if (position.y > 0) {
            if (!m_closed[position.y - 1][position.x]) {
                adjacents.push_back(&m_grid[position.y - 1][position.x]);
            }
        }

        return adjacents;
    }
    /**
     * @brief Reconstrói o caminho final percorrendo os ponteiros previous de trás para frente.
     * Vai da célula da comida até a cabeça da cobra e depois inverte o vetor.
     *  @param final_cell Ponteiro para a célula onde a comida foi encontrada.
     * @return Solution O caminho ordenado do início ao fim.
     */
    Solution build_solution(Cell* final_cell) {
        Solution solution;
        Cell* current = final_cell;

        while (current != nullptr) {
            solution.push_back(current->pos);
            current = current->previous;
        }

        std::reverse(solution.begin(), solution.end());
        return solution;
    }
    /**
     * @brief Reconstrói o corpo da cobra considerando o caminho simulado e o corpo antigo.
     * Esta função é muito importante: ela combina o caminho obtido pelo algoritmo
     * com o pedaço da cauda antiga que ainda não se moveu. Isso evita que a cobra bata
     * na própria cauda ou permite que ela ocupe o espaço que a cauda acabou de liberar.
     *  @param head Ponteiro para a célula atual sendo explorada.
     * @return std::vector<Pos> Vetor contendo todas as posições ocupadas pela cobra.
     */
    std::vector<Pos> get_snake_body(Cell* head) {
        std::vector<Pos> body;
        Cell* current = head;

        if (head->pos.x == m_initial.x && head->pos.y == m_initial.y &&
            !initial_snake_body.empty()) {
            return initial_snake_body;
        }

        for (int i = 0; i < snake_size && current != nullptr; i++) {
            body.push_back(current->pos);
            current = current->previous;
        }
        //resolve o problema da cobra passar pelo prorpio corpo
        if (body.size() < snake_size && !initial_snake_body.empty()) {
            for (size_t i = 1; i < initial_snake_body.size() && body.size() < snake_size; i++) {
                body.push_back(initial_snake_body[i]);
            }
        }

        return body;
    }

    bool collides_with_snake(Pos position, const std::vector<Pos>& snake_body) {
        for (size_t i = 0; i < snake_body.size() - 1; i++) {
            if (snake_body[i].x == position.x && snake_body[i].y == position.y) {
                return true;
            }
        }
        return false;
    }
};
