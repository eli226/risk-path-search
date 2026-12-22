#include "gen_graph.h"

bool genGraph::coin() {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(coin_gen_) < q_;
}

void genGraph::distribution_by_layers() {
    if (layer_count_ > vertex_) throw std::invalid_argument("layerts > vertex !\n");
    if (layer_count_ == 0) throw std::invalid_argument("layers count == 0");

    for (auto& l : layers_) l.clear();

    for (uint32_t i = 0; i < layer_count_; ++i) {
        layers_[i].push_back(i);
    }

    std::seed_seq ss{seed_, kLayers};
    std::mt19937 gen(ss);
    std::uniform_int_distribution<uint32_t> dist(0, layer_count_ - 1);
    for (uint32_t j = layer_count_; j < vertex_; ++j) {
        uint32_t layer = dist(gen);
        layers_[layer].push_back(j);
    }
}

std::vector<std::vector<uint32_t>> genGraph::generation() {
    distribution_by_layers();
    for (auto& i : graph_) i.clear();

    for (uint32_t i = 0; i < layers_.size(); ++i) {
        for (uint32_t j = 0; j < layers_[i].size(); ++j) {
            for (uint32_t k = i + 1; k < layers_.size(); ++k) {
                for (uint32_t l = 0; l < layers_[k].size(); ++l) {
                    if (coin()) {
                        graph_[layers_[i][j]].push_back(layers_[k][l]);
                    }
                }
            }
        }
    }
    return graph_;
}