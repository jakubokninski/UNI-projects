#ifndef GRAPH_LIST_H
#define GRAPH_LIST_H

#include "Graph.h"

// reprezentacja listowa - dla kazdego wierzcholka lista par (sasiad, waga)
class GraphList : public Graph {
public:
    explicit GraphList(int n);

    void addEdge(int u, int v, int weight) override;
    int vertexCount() const override;
    bool hasEdge(int u, int v) const override;
    int getWeight(int u, int v) const override;
    std::vector<std::pair<int,int>> neighbors(int v) const override;
    void print() const override;

private:
    int n;
    std::vector<std::vector<std::pair<int,int>>> adj;
};

#endif
