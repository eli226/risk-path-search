#include "../includes/world.h"
#include "graph.h"
#include <stdexcept>

bool World::find(uint32_t id) {
    if (id >= checked_.size()) throw std::invalid_argument("Wrong ID");

    if (checked_[id]) return true;
    return false;
}

EdgeState World::check(uint32_t id) {
    if (id >= edges_state_.size()) throw std::out_of_range("Invalid edge ID");
    if (find(id)) throw std::logic_error("Edge already checked");
    if (budget_ == 0) throw std::runtime_error("Budget exhausted");

    checked_[id] = true;
    --budget_;
    return edges_state_[id];
}
void World::distribute_states(const Graph& graph) {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for (uint32_t i = 0; i < graph.GetGraphSize(); ++i) {
        for (const Edge& e : graph.neighbors(i)) {
            double r = dist(gen_);
            if (r < e.p) {
                edges_state_[e.id] = EdgeState::ON;
            } else {
                edges_state_[e.id] = EdgeState::OFF;
            }
        }
    }
}
