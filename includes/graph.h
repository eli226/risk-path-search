#ifndef UNTITLED3_GRAF_H
#define UNTITLED3_GRAF_H
#include <vector>
#include <fstream>
#include <random>
#include "seeds/seeds.h"

struct Edge {
    uint32_t id;
    uint32_t to;
    double p;
};

class Graph {
    std::vector<std::vector<Edge>> adj_;
    uint32_t edge_id_ = 0;
    uint32_t vertex_;
    std::mt19937 prob_gen_;
public:
    Graph(std::ifstream& in, uint32_t seed)  {
        if (in.is_open()) {
            uint32_t insert_vertex;

            if (in >> insert_vertex && insert_vertex > 0) {
                std::seed_seq ss {seed, kProbs};
                prob_gen_.seed(ss);

                vertex_ = insert_vertex;
                adj_.resize(insert_vertex);
                read(in);
            } else throw std::invalid_argument("in returned void argument");
        }
        else throw std::runtime_error("File don't open");
    }
    Graph(const std::vector<std::vector<uint32_t>> &topology, uint32_t seed) :
     vertex_(topology.size()){
        std::seed_seq ss {seed, kProbs};
        prob_gen_.seed(ss);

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
    void build_graph(const std::vector<std::vector<uint32_t>> &topology);
    double next_probs();
};

#endif //UNTITLED3_GRAF_H