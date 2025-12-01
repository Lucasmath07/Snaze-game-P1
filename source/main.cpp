#include <array>
#include <cstddef>
#include <iostream>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>

constexpr std::size_t BOARD_SIZE = 100;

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
  /*
  * conversar sobre:
  * será necessário definir o tamanho do  grid
  * vamos manter o tamanho limite 100x100, mas nem todos os grids serão 100x100,
  * então precisaremos definir os limites
  * */
 int line_max{};
 int col_max{};

public:
  Room(Pos p_target, Pos p_initial, Grid p_grid, int p_line_max, int p_col_max)
      : m_target(p_target), m_grid(p_grid), m_initial(p_initial), line_max(p_line_max), col_max(p_col_max) {
    //mudanças para copiar somente o tamanho do room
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

    for (auto i{0}; i < line_max; i++) {
      for (auto k{0}; k < col_max; k++) {
        auto is_closed = m_closed[i][k];
        char rp = is_closed ? '#' : ' ';

        auto current_pos = Pos(k, i);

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
    for (auto i{0}; i < line_max; i++) {
      for (auto k{0}; k < col_max; k++) {
        auto is_closed = m_closed[i][k];
        char rp = is_closed ? '#' : ' ';

        if (i == m_initial.y && k == m_initial.x)
          rp = '-';

        if (i == m_target.y && k == m_target.x)
          rp = '@';

        result << rp;
      }

      result << "\n";
    }

    return result.str();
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

    path.push(&m_grid[m_initial.x][m_initial.y]);
    visited.insert(m_initial);

    while (!path.empty()) {
      auto current = path.front();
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

std::vector<Room> load_rooms(const std::string filename){
  std::vector<Room> rooms;
  std::ifstream file(filename);
  

  if(!file.is_open()){
    std::cout << "Não consegui abri o arquivo: " << filename << "\n";
    return rooms; //ver com calma se é isso mesmo
  }
  
  while(true){
    int line_max{};
    int col_max{};
    
    //tenta pegar os valores do tamanho da linha e coluna
    file >> line_max >> col_max;

    if(file.fail()){
      break; //fim de arquivo
    }
    std::string trash;
    getline(file,trash); //o file >> line_max ... deixa passar o \n aí da um erro no getline

    Grid temp_grid;
    Pos m_target(5,3);
    Pos m_initial(0,0);
    //vai percorrer só o tamanho do grid
    for(int i =0; i< line_max; i++){
      std::string line;
      std::getline(file, line);

      for(int j = 0; j< col_max; j++){
        char pos_readed;
        if(j < line.size()){
          pos_readed = line[j];
        } else{
          pos_readed = ' '; //fica como "vazio"
        }

        Pos current_position(i,j);
        bool is_closed = false;
        //parede
        if(pos_readed == '#'){
          is_closed = true;
        }
        //posição inicial
        else if(pos_readed == '&'){
          m_initial = current_position;
          is_closed = false; //ver com calma
        }
        //target
        else if( pos_readed == '@'){
          m_target = current_position;
          is_closed = false;
        }

        temp_grid[i][j].pos = current_position;
        temp_grid[i][j].closed = is_closed;
        temp_grid[i][j].previous = nullptr; //ver se é isso mesmo
      }
    }
    
    Room temp(m_target, m_initial, temp_grid, line_max, col_max);
    rooms.push_back(temp);
  }
  file.close();
  return rooms;
}

int main(int argc, char *argv[]) {
  
//--------- TESTE DO BFS -------------------------------------------
  //Grid simulation_grid = makeSnakingWallMap();
  //Pos target = {4, 2};
  //Pos initial = {7, 7};
  // Pos initial = {7, 7};
  //Room room(target, initial, simulation_grid);

  //std::cout << room.printGrid();

  //std::cout << "---------------------\n";

  //room.search_solution();
  //
  //std::cout << room.printSolution();



//----------- TESTE DA LEITURA DE ARQUIVOS -------------------------
  //auto rooms = load_rooms("../assets/level_test2.dat");
  auto rooms = load_rooms("../assets/levels_2.dat");
  if(rooms.empty()){
    std::cout << "ERRO: Nenhum nivel carregado\n";
  }

  std::cout << "Carregou " << rooms.size() << "\n";

  Room current_room = rooms[1]; 

  std::cout << current_room.printGrid();
  std::cout << "----------------------\n\n";
  current_room.search_solution();
  std::cout << current_room.printSolution();


  return 0;
}
