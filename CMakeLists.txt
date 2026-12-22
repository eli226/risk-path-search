cmake_minimum_required(VERSION 4.1)
project(untitled3)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled3 main/main.cpp
        includes/graph.h
        src/graph.cpp
        includes/gen_graph.h
        src/world.cpp
        includes/world.h
        src/gen_graph.cpp
        src/strategy.cpp
        includes/strategy.h
        includes/seeds/seeds.h
)
target_include_directories(untitled3 PRIVATE
        ${CMAKE_SOURCE_DIR}/includes)

target_compile_options(untitled3 PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
target_link_options(untitled3 PRIVATE -fsanitize=address,undefined)