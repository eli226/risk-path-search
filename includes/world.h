#ifndef UNTITLED3_WORLD_H
#define UNTITLED3_WORLD_H
#include <vector>
#include <random>
#include "graph.h"
#include "seeds/seeds.h"

enum class EdgeState {
    ON,
    OFF
};

class World {
    std::vector<EdgeState> edges_state_;
    std::vector<bool> checked_;
    uint32_t budget_;
    std::mt19937 gen_;
public:
    World(const Graph& graph, uint32_t budget, uint32_t seed) : budget_(budget) {
        const uint32_t edge_count = graph.GetEdgeCount();
        checked_.resize(edge_count);
        edges_state_.resize(edge_count);

        std::seed_seq ss {seed, kWorld};
        gen_.seed(ss);
        distribute_states(graph);
    }

    bool find(uint32_t id);
    EdgeState check(uint32_t id);

private:
    void distribute_states(const Graph& graph);
};

#endif //UNTITLED3_WORLD_H