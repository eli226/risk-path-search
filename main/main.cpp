#include "graph.h"
#include "world.h"
#include "gen_graph.h"
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream in;
    std::ofstream out;
    in.open("../data/data.txt");
    out.open("../data/out.txt");

    std::vector<uint32_t> targets {8, 9};
    uint32_t start = 0, B = 5;
    try {
        if(in.is_open() && out.is_open()) {
            genGraph graph(10, 5, 42, 0.5);
            Graph obj(graph.generation(),  42);
            Graph obj_in(in, 42);
            World world(obj, B, 42);

        }
    } catch (const std::exception& e) {
        std::cerr <<e.what() << '\n';
        return 1;
    }

    in.close();
    out.close();
    return 0;
}