#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <array>
#include <algorithm>
#include <filesystem>
#include "room.h"
#include "pos.h"
#include "cell.h"

namespace fs = std::filesystem;

class SnazeSimulation {
public:
    enum GameState{
        MENU = 0,
        ANIMATING,
        QUITTING
    };
    GameState current_state;
    Room m_room;
    std::vector<Room> m_rooms;
    std::string path;
    std::vector<std::string> arguments;
    int argc;

    SnazeSimulation();
    SnazeSimulation(int p_argc, char* p_argv[]) : argc(p_argc) {
        //converte automaticamente o array de C para vector de C++ (faciilta a busca dos argumentos)
        for (int i = 0; i < p_argc; ++i) {
            arguments.push_back(std::string(p_argv[i]));
        }
    }

    

    std::vector<Room> load_rooms(const std::string filename) {
    std::vector<Room> rooms;

    fs::path path(filename);
    if(!fs::exists(path)){
        std::cout << "Erro: not found file " << filename << "\n";
        return rooms; //TODO: conferir se o retorno é esse mesmo
    }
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

    void Initialize(){
        int arg_lives{};
        int arg_food{};
        for (int i = 1; i < argc; i++){
            if(arguments[i] == "--help"){
                //TODO:fazer mensagem
            }
            else if(arguments[i] == "--fps" && i+1 < argc){
                //TODO: configurar na animação
            }
            else if(arguments[i] == "--lives" && i+1 < argc){
                try{
                    arg_lives = std::stoi(arguments[i+1]);
                    i++;
                } 
                catch (const std::invalid_argument& e) {
                    std::cerr << "Erro: O valor digitado nao e um numero!\n";
                }
                
            }
            else if(arguments[i] == "--food" && i+1 < argc){
                try{
                    arg_food = std::stoi(arguments[i+1]);
                    i++;
                } 
                catch (const std::invalid_argument& e) {
                    std::cerr << "Erro: O valor digitado nao e um numero!\n";
                }
                
            } else {
                path = arguments[i]; //toma como arquivo
            }
        }
        m_rooms = load_rooms(path);
        if (!m_rooms.empty()) {
            m_room = m_rooms[0]; //ver forma de passar por todos os niveis
            m_room.lives = arg_lives;
            m_room.food_qtd = arg_food;

        } else {
            std::cout << "ERRO: Nenhum nivel foi carregado do arquivo!\n";
            current_state = QUITTING;
        }

    }
    void ProcessEvents(){
        if(current_state == MENU){
            std::cout << " ---> Welcome to the classic Snake Game <---\n";
            std::cout << std::string(20,' ') << "copyright DIMAP/UFRN 2017-2025\n";
            std::cout << std::string(60,'-') << "\n";
            std::cout << " Levels loaded: " << m_rooms.size() << " | ";
            std::cout << "Snake lives: " << m_room.lives << " | ";
            std::cout << "Apples to eat: " << m_room.food_qtd << "\n";
            std::cout << " Clear all levels to win the game. Good luck!!!\n";
            std::cout << std::string(60,'-') << "\n";
            std::cout << ">>> Press <ENTER> to start the game!\n";
            m_room.printGame(m_room.printGrid());
            std::string line;
            std::getline(std::cin, line);
            if(line.empty()){
                current_state = ANIMATING;
            }
            
        }
        else if(current_state == ANIMATING){

        }
        else if(current_state == QUITTING){

        }
    }
    void Render(std::string room){
        m_room.printGame(room);
        //TODO: fazer logica da animação
    }
    void run() {
        Initialize(); 
        current_state = MENU;

        while (current_state != QUITTING) {
            ProcessEvents();
            
            if (current_state == ANIMATING) {
                Render(m_room.printGrid());
                std::string temp;
                std::getline(std::cin, temp); //só pra segurar e nao ficar piscando
                if(temp.empty()){
                    continue;
                } else{
                    current_state = QUITTING;
                }
            }
        }
    }
};