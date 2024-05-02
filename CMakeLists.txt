cmake_minimum_required(VERSION 3.26)
project(proj2)

set(CMAKE_CXX_STANDARD 17)

add_executable(proj2 src/Main.cpp
        inc/Node.hpp
        src/Node.cpp
        src/TSP.cpp
        inc/Menu.hpp
        src/Menu.cpp)
