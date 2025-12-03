#include <fstream>
#include <iostream>
#include <string>

#include "../lib/room.h"
#include "../lib/snaze_simulation.h"

std::vector<Room> load_rooms(const std::string filename) {
  std::vector<Room> rooms;
  std::ifstream file(filename);

  if (!file.is_open()) {
    std::cout << "Não consegui abri o arquivo: " << filename << "\n";
    return rooms; // ver com calma se é isso mesmo
  }

  while (true) {
    int line_max{};
    int col_max{};

    // tenta pegar os valores do tamanho da linha e coluna
    file >> line_max >> col_max;

    if (file.fail()) {
      break; // fim de arquivo
    }
    std::string trash;
    getline(file, trash); // o file >> line_max ... deixa passar o \n aí da um
                          // erro no getline

    Grid temp_grid;
    Pos m_target(7, 1);
    Pos m_initial(0, 0);
    // vai percorrer só o tamanho do grid
    for (int y = 0; y < line_max; y++) {
      std::string line;
      std::getline(file, line);

      for (int x = 0; x < col_max; x++) {
        char pos_readed;
        if (x < line.size()) {
          pos_readed = line[x];
        } else {
          pos_readed = ' '; // fica como "vazio"
        }

        Pos current_position(x, y);
        bool is_closed = false;
        // parede
        if (pos_readed == '#' or pos_readed == '.') {
          is_closed = true;
        }
        // posição inicial
        else if (pos_readed == '&') {
          m_initial = current_position;
          is_closed = false; // ver com calma
        }
        // target
        else if (pos_readed == '@') {
          m_target = current_position;
          is_closed = false;
        }

        temp_grid[y][x].pos = current_position;
        temp_grid[y][x].closed = is_closed;
        temp_grid[y][x].previous = nullptr; // ver se é isso mesmo
      }
    }

    Room temp(m_target, m_initial, temp_grid, line_max, col_max);
    rooms.push_back(temp);
  }

  file.close();
  return rooms;
}


int main(int argc, char *argv[]) {
/*
  auto rooms = load_rooms("../assets/big_race.dat");
  if (rooms.empty()) {
    std::cout << "ERRO: Nenhum nivel carregado\n";
  }

  // std::cout << "Carregou " << rooms.size() << "\n";

  Room current_room = rooms[0];

  std::cout << current_room.printGrid();
  // std::cout << "----------------------\n\n";

  current_room.search_solution();

  std::cout << current_room.printSolution();
  std::cout << "\n\n";
  std::cout << std::string(50,'-') << "\n";

  current_room.printGame(current_room.printGrid());
*/
  SnazeSimulation game(argc,argv);
  game.run();
  
  return 0;
}
