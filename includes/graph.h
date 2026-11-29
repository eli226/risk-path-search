#ifndef UNTITLED3_GRAF_H
#define UNTITLED3_GRAF_H
#include <vector>
#include <fstream>
#include <random>

struct Edge {
    uint32_t id;
    uint32_t to;
    double p;
};

class Graph {
    std::vector<std::vector<Edge>> adj_;
    std::vector<uint32_t> targets_;
    uint32_t start_;
    uint32_t edge_id_ = 0;
    uint32_t vertex_;
    std::mt19937 prob_gen_;
public:
    Graph(std::ifstream& in, const uint32_t start, const std::vector<uint32_t> &targets) :
    targets_(targets), start_(start) {
        uint32_t insert_vertex;
        in >> insert_vertex;
        vertex_ = insert_vertex;
        adj_.resize(insert_vertex);

        read(in);
    }
    Graph(const std::vector<std::vector<uint32_t>> &topology, const uint32_t start,
        const std::vector<uint32_t> &targets, uint32_t seed) :
     start_(start), targets_(targets), prob_gen_(seed + 2) {

        adj_.resize(topology.size());
        build_graph(topology);
    }
    const std::vector<Edge>& neighbors(uint32_t vertex) const;
    uint32_t GetGraphSize() const { return vertex_; }
    size_t GetEdgeCount() const;

private:
    //методы инициализации конструктора читающего с файла
    void read(std::ifstream& in);
    void add_edge(uint32_t from, uint32_t to, double p_e);

    //методы инициализации конструктора получающего на вход граф
    void build_graph(const std::vector<std::vector<uint32_t>>& topology);
    double next_probs();
};

#endif //UNTITLED3_GRAF_H