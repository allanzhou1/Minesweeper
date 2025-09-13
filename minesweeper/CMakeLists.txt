cmake_minimum_required(VERSION 3.29)
project(minesweeper)

set(CMAKE_CXX_STANDARD 20)

add_executable(minesweeper minesweeper.cpp
        Tile.cpp
        Tile.h
        Toolbox.cpp
        Toolbox.h
        GameState.cpp
        GameState.h
        Button.cpp
        Button.h
        minesweeper.h)

set(SFML_DIR "C:/Libraries/SFML-2.5.1/lib/cmake/SFML")
find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)

target_link_libraries(minesweeper sfml-graphics sfml-audio)

