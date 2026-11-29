#include "graph.h"
#include "world.h"
#include "gen_graph.h"
#include <fstream>
#include <iostream>
#include <string>

void print_node(uint32_t u, const std::string& prefix, bool last, bool root,
                const std::vector<std::vector<uint32_t>>& adj,
                const std::vector<uint32_t>& layer_of,
                std::vector<bool>& seen) {
    std::cout << prefix;
    if (!root) std::cout << (last ? "└─ " : "├─ ");
    std::cout << u << " [L" << layer_of[u] << "]";
    if (seen[u]) { std::cout << " (уже показана выше)\n"; return; }
    std::cout << '\n';
    seen[u] = true;

    std::string child = prefix + (root ? "" : (last ? "   " : "│  "));
    for (size_t i = 0; i < adj[u].size(); ++i)
        print_node(adj[u][i], child, i + 1 == adj[u].size(), false,
                   adj, layer_of, seen);
}

void print_tree(const std::vector<std::vector<uint32_t>>& layers,
                const std::vector<std::vector<uint32_t>>& adj) {
    size_t n = adj.size();
    std::vector<uint32_t> layer_of(n), indeg(n, 0);
    for (uint32_t k = 0; k < layers.size(); ++k)
        for (uint32_t v : layers[k]) layer_of[v] = k;
    for (const auto& list : adj)
        for (uint32_t v : list) ++indeg[v];

    std::vector<bool> seen(n, false);
    for (uint32_t u = 0; u < n; ++u)
        if (indeg[u] == 0)
            print_node(u, "", true, true, adj, layer_of, seen);
}

int main() {
    std::ifstream in;
    std::ofstream out;
    in.open("../data/data.txt");
    out.open("../data/out.txt");

    uint32_t B = 5;

    std::vector<uint32_t> targets {8, 9};
    uint32_t start = 0;
    try {
        if(in.is_open() && out.is_open()) {
            genGraph graph(10, 5, 42, 0.5);
            Graph obj(graph.generation(), start, targets, 42);
            World(obj, B);

            std::vector<std::vector<uint32_t>> adj = graph.generation();
            print_tree(graph.getLayers(), adj);
        }
    } catch (const std::exception& e) {
        std::cerr <<e.what() << '\n';
        return 1;
    }

    in.close();
    out.close();
    return 0;
}