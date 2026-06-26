cmake_minimum_required(VERSION 3.10)
project(myls C)

set(CMAKE_C_STANDARD 99)

add_executable(ls
        src/entries.c
        src/format.c
        src/terminal.c
        src/main.c
)

target_include_directories(ls PRIVATE include)

set(CMAKE_BUILD_TYPE Debug)