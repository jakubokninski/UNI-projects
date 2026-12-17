#ifndef GRAPH_MATRIX_H
#define GRAPH_MATRIX_H

#include "Graph.h"

// reprezentacja macierzowa - macierz n x n, wartosc = waga lub NO_EDGE
class GraphMatrix : public Graph {
public:
    explicit GraphMatrix(int n);

    void addEdge(int u, int v, int weight) override;
    int vertexCount() const override;
    bool hasEdge(int u, int v) const override;
    int getWeight(int u, int v) const override;
    std::vector<std::pair<int,int>> neighbors(int v) const override;
    void print() const override;

private:
    int n;
    std::vector<std::vector<int>> matrix;
};

#endif
