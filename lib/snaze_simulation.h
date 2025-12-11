#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <array>
#include <algorithm>
#include <filesystem>
#include <chrono>
#include <thread>
#include <random>
#include "room.h"
#include "pos.h"
#include "cell.h"

namespace fs = std::filesystem;
/**
 * @brief Gerencia o loop principal, estados do jogo e entrada do usuário.
 */
class SnazeSimulation {
public:
    enum GameState{
        MENU = 0,
        SOLVING,      // Finding path to food
        ANIMATING,    // Showing snake movement
        WAITING,      // Waiting for user input between levels
        LEVEL_COMPLETE,
        GAME_OVER,
        QUITTING
    };
    GameState current_state;
    Room m_room;
    std::vector<Room> m_rooms;
    size_t current_level = 0;
    std::string path;
    std::vector<std::string> arguments;
    int argc;
    int fps = 4; // Default FPS for animation
    int frame_delay_ms = 250; // Milliseconds per frame (1000/fps)
    std::random_device rd;
    std::mt19937 gen;

    SnazeSimulation() : gen(rd()) {};
    SnazeSimulation(int p_argc, char* p_argv[]) : argc(p_argc), gen(rd()) {
        //converte automaticamente o array de C para vector de C++ (faciilta a busca dos argumentos)
        for (int i = 0; i < p_argc; ++i) {
            arguments.push_back(std::string(p_argv[i]));
        }
    }

    /**
     * Generate a new random food position that is not a wall and not occupied by snake
     */
    void spawn_new_food() {
        std::uniform_int_distribution<> dis_x(0, m_room.col_max - 1);
        std::uniform_int_distribution<> dis_y(0, m_room.line_max - 1);

        Pos new_target;
        bool valid_position = false;

        // Keep trying until we find a valid position
        while (!valid_position) {
            new_target.x = dis_x(gen);
            new_target.y = dis_y(gen);

            // Check if position is not a wall and not the current snake head
            if (!m_room.m_closed[new_target.y][new_target.x] &&
                (new_target.x != m_room.m_current_head.x || new_target.y != m_room.m_current_head.y)) {
                valid_position = true;
            }
        }

        m_room.m_target = new_target;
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
        std::cout << "Erro: couldn't open the file: " << filename << "\n";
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

    void show_help() {
        std::cout << "\n=== SNAZE - Snake in a Maze ===\n\n";
        std::cout << "Usage: snaze [OPTIONS] <level_file.dat>\n\n";
        std::cout << "Options:\n";
        std::cout << "  --lives <n>    Set number of lives (default: 5)\n";
        std::cout << "  --food <n>     Set number of food items to collect per level (default: 10)\n";
        std::cout << "  --fps <n>      Set animation frames per second (default: 4)\n";
        std::cout << "  --help         Display this help message\n\n";
        std::cout << "Example:\n";
        std::cout << "  snaze --lives 3 --food 5 --fps 8 assets/maze.dat\n\n";
    }

    void Initialize(){
        int arg_lives = 5;   // Default lives
        int arg_food = 10;   // Default food per level

        for (int i = 1; i < argc; i++){
            if(arguments[i] == "--help"){
                show_help();
                current_state = QUITTING;
                return;
            }
            else if(arguments[i] == "--fps" && i+1 < argc){
                try{
                    fps = std::stoi(arguments[i+1]);
                    if (fps <= 0) fps = 4; // Ensure positive FPS
                    frame_delay_ms = 1000 / fps;
                    i++;
                }
                catch (const std::invalid_argument& e) {
                    std::cerr << "Erro: the FPS value is not valid!\n";
                }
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
                path = arguments[i]; // Take as file
            }
        }

        m_rooms = load_rooms(path);
        if (!m_rooms.empty()) {
            current_level = 0;
            m_room = m_rooms[current_level];
            m_room.lives = arg_lives;
            m_room.food_qtd = arg_food;
        } else {
            std::cout << "ERRO: Nenhum nivel foi carregado do arquivo!\n";
            current_state = QUITTING;
        }
    }
    void clear_screen() {
        // ANSI escape code to clear screen
        std::cout << "\033[2J\033[1;1H";
    }

    void ProcessEvents(){
        switch(current_state) {
            case MENU: {
                clear_screen();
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
                current_state = SOLVING;
                break;
            }

            case SOLVING: {
                std::cout << "\nFinding path to food...\n";
                m_room.search_solution();

                if (m_room.lose) {
                    // No solution found
                    if (m_room.lives > 0) {
                        m_room.lives--;
                        m_room.lives_lost++;
                        m_room.lose = false;
                        m_room.reset();
                        current_state = WAITING;
                    } else {
                        current_state = GAME_OVER;
                    }
                } else {
                    std::cout << "Solution found! Path length: " << m_room.m_solution.size() << "\n";
                    current_state = ANIMATING;
                }
                break;
            }

            case ANIMATING: {
                // Animation happens in Render()
                // This state just checks for completion
                break;
            }

            case WAITING: {
                clear_screen();
                m_room.printGame(m_room.printGrid());

                if (m_room.is_level_complete()) {
                    std::cout << "\n>>> Level Complete! Press <ENTER> for next level.\n";
                    current_level++;

                    if (current_level >= m_rooms.size()) {
                        current_state = LEVEL_COMPLETE;
                    } else {
                        std::string line;
                        std::getline(std::cin, line);


                        unsigned short old_lives = m_room.lives;
                        int old_score = m_room.score;
                        unsigned short old_food_qtd = m_room.food_qtd;

                        m_room = m_rooms[current_level];

                        m_room.lives = old_lives;
                        m_room.score = old_score;
                        m_room.food_qtd = old_food_qtd;
                        // Load next level

                        
                        
                        spawn_new_food();
                        current_state = SOLVING;
                    }
                } else if (m_room.lose) {
                    std::cout << "\n>>> Press <ENTER> to try again.\n";
                    std::string line;
                    std::getline(std::cin, line);
                    current_state = SOLVING;
                } else {
                    // Food collected, need to find next food
                    std::cout << "\n>>> Food collected! Press <ENTER> to continue.\n";
                    std::string line;
                    std::getline(std::cin, line);
                    // Update initial position to current head before reset
                    m_room.m_initial = m_room.m_current_head;
                    // Spawn new random food position
                    spawn_new_food();
                    m_room.reset();
                    current_state = SOLVING;
                }
                break;
            }

            case LEVEL_COMPLETE: {
                clear_screen();
                std::cout << "\n";
                std::cout << std::string(60, '=') << "\n";
                std::string color_green = "\033[32m";
                std::string color_white = "\033[0m";
                std::cout << color_green + "      CONGRATULATIONS! YOU WON!      " + color_white+ "\n" ;
                std::cout << std::string(60, '=') << "\n";
                std::cout << "\n Final Score: " << m_room.score << "\n";
                std::cout << " Lives Remaining: " << m_room.lives << "\n";
                std::cout << " Levels Cleared: " << m_rooms.size() << "\n";
                std::cout << std::string(60, '=') << "\n";
                current_state = QUITTING;
                break;
            }

            case GAME_OVER: {
                clear_screen();
                std::cout << "\n";
                std::cout << std::string(60, '=') << "\n";
                std::string color_red = "\033[32m";
                std::string color_white = "\033[0m";
                std::cout << color_red+"           GAME OVER!           "+color_white+"\n";
                std::cout << std::string(60, '=') << "\n";
                std::cout << "\n Final Score: " << m_room.score << "\n";
                std::cout << " Food Eaten: " << m_room.food_eaten << " of " << m_room.food_qtd << "\n";
                std::cout << " Level Reached: " << (current_level + 1) << " of " << m_rooms.size() << "\n";
                std::cout << std::string(60, '=') << "\n";
                current_state = QUITTING;
                break;
            }

            case QUITTING:
                // Do nothing, will exit
                break;
        }
    }
    void Render(){
        if (current_state == ANIMATING) {
            clear_screen();
            m_room.printGame(m_room.printGrid());

            // Advance animation
            bool continue_animation = m_room.advance_animation();

            if (!continue_animation) {
                // Animation complete - reached food or end of path
                current_state = WAITING;
            } else {
                // Sleep to control FPS
                std::this_thread::sleep_for(std::chrono::milliseconds(frame_delay_ms));
            }
        }
    }

    void run() {
        Initialize();

        if (current_state == QUITTING) {
            return; // Exit if --help was used
        }

        current_state = MENU;

        while (current_state != QUITTING) {
            ProcessEvents();
            Render();
        }

        std::cout << "\nThank you for playing SNAZE!\n";
    }
};