#include "graph.h"
#include <fstream>
#include <random>
#include <stdexcept>

void Graph::read(std::ifstream& in) {
    uint32_t from, to;
    double p_e;
    while (in >> from >> to >> p_e) {
        add_edge(from, to, p_e);
    }
}

void Graph::add_edge(uint32_t from, uint32_t to, double p_e) {
    if (from >= vertex_ || to >= vertex_) throw std::out_of_range("Invalid vertex");
    if (p_e < 0 || p_e > 1) throw std::invalid_argument("The parameter P can be in the range from 0 to 1");

    Edge e{edge_id_, to, p_e};
    adj_[from].push_back(e);
    ++edge_id_;
}

double Graph::next_probs() {
    std::uniform_real_distribution<double> dist(0.2, 0.9);
    return dist(prob_gen_);
}

void Graph::build_graph(const std::vector<std::vector<uint32_t>> &topology) {
    Edge e{};

    for (uint32_t from = 0; from < topology.size(); ++from) {
        for (auto& to : topology[from]) {
            Edge e{edge_id_, to, Graph::next_probs()};
            adj_[from].push_back(e);
            ++edge_id_;
        }
    }
}

size_t Graph::GetEdgeCount() const {
    size_t count = 0;
    for (auto& to : adj_) {
        count += to.size();
    }
    return count;
}

const std::vector<Edge> &Graph::neighbors(uint32_t from) const {
    if (from >= vertex_)  throw std::out_of_range("Invalid vertex");
    return adj_[from];
}