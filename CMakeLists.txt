cmake_minimum_required(VERSION 4.1)
project(untitled3)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled3 main/main.cpp
        includes/Graph.h
        src/Graph.cpp
        includes/gen_graph.h
        src/world.cpp
        includes/world.h
        src/gen_graph.cpp
)
target_include_directories(untitled3 PRIVATE
        ${CMAKE_SOURCE_DIR}/includes)