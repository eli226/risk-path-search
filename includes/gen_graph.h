#ifndef UNTITLED3_GEN_MULTI_LVL_GRAPH_H
#define UNTITLED3_GEN_MULTI_LVL_GRAPH_H
#include <vector>
#include <random>
#include <stdexcept>
#include <cstdint>
#include "seeds/seeds.h"

class genGraph {
    uint32_t vertex_;
    uint32_t layer_count_;
    uint32_t seed_;
    std::mt19937 coin_gen_;
    double q_;
    std::vector<std::vector<uint32_t>> graph_;
    std::vector<std::vector<uint32_t>> layers_;
public:
    genGraph(uint32_t vertex, uint32_t layer_count, uint32_t seed, double q) :
    vertex_(vertex), layer_count_(layer_count), seed_(seed), q_(q) {
        if (vertex < layer_count)
            throw std::logic_error("the number of vertices should be >= more than the number of layers");
        if (q_ < 0 || q_ > 1)
            throw std::invalid_argument("q should be 0 <= q <= 1");

        std::seed_seq ss{seed, kEdges};
        coin_gen_.seed(ss);
        graph_.resize(vertex);
        layers_.resize(layer_count);
    }
    std::vector<std::vector<uint32_t>> generation();
    std::vector<std::vector<uint32_t>> getLayers() { return layers_;}
private:
    bool coin();
    void distribution_by_layers();
};

#endif //UNTITLED3_GEN_MULTI_LVL_GRAPH_H