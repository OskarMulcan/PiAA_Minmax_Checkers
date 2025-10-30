cmake_minimum_required(VERSION 3.26)
project(checkers)

set(CMAKE_CXX_STANDARD 23)

add_executable(checkers main.cpp
        Game.cpp
        AI.cpp
        Board.cpp
        GameResult.cpp)
