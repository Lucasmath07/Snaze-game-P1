cmake_minimum_required(VERSION 3.10)

# Project name and version
project(SNAZE VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

# Source files
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/source/main.cpp
)

# Header files (for IDE support)
set(HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/solver.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/bfs_solver.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/dfs_solver.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/room.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/snaze_simulation.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/cell.h
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/pos.h
)

# Create executable
add_executable(snaze ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(snaze PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# Link with threading library (required for std::this_thread)
find_package(Threads REQUIRED)
target_link_libraries(snaze PRIVATE Threads::Threads)

# Print build information
message(STATUS "=== SNAZE - Snake in a Maze ===")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "Source directory: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "Binary directory: ${CMAKE_CURRENT_BINARY_DIR}")
