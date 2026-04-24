cmake_minimum_required(VERSION 3.10)
project(final)

set(CMAKE_CXX_STANDARD 20)

add_executable(final main.cpp
        game.h
)

# Also build the required 'code' binary for OJ
add_executable(code main.cpp game.h)
