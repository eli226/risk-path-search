#ifndef UNTITLED3_WORLD_H
#define UNTITLED3_WORLD_H
#include <vector>
#include <random>
#include "graph.h"

enum class EdgeState {
    ON,
    OFF
};

class World {
    std::vector<EdgeState> edges_state_;
    std::vector<bool> checked_;
    uint32_t budget_;
    uint32_t count_;
    std::mt19937 seed__;
public:
    World(const Graph& graph, uint32_t budget, uint32_t seed) : budget_(budget), seed__(seed + 3) {
        const uint32_t edge_count = graph.GetEdgeCount();
        checked_.resize(edge_count);
        edges_state_.resize(edge_count);

        std::mt19937 gen(seed__);
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        //нужно пройти по всему графу и для каждого ребра сгенерировать ON или OFF
        for (uint32_t i = 0; i < graph.GetGraphSize(); ++i) {
            for (const Edge& e : graph.neighbors(i)) {
                double r = dist(gen);
                if (r < e.p) {
                    edges_state_[e.id] = EdgeState::ON;
                } else {
                    edges_state_[e.id] = EdgeState::OFF;
                }
            }
        }
    }

    bool find(uint32_t id);
    EdgeState check(uint32_t id);

};

#endif //UNTITLED3_WORLD_H