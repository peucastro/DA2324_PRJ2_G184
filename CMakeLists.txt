cmake_minimum_required(VERSION 3.10)
project(DA2324_PRJ1_G184)

set(CMAKE_CXX_STANDARD 17)

set(SOURCE_FILES
        src/Menu.cpp
        src/Node.cpp
        src/TSP.cpp
        src/Utils.cpp
        src/main.cpp
        test/parsingTest.cpp
        test/btTest.cpp
        test/aproxTest.cpp
)

include_directories(inc)

add_executable(DA2324_PRJ2_G184 ${SOURCE_FILES})
