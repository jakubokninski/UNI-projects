#include "GraphMatrix.h"
#include <iostream>
#include <iomanip>

GraphMatrix::GraphMatrix(int vertices)
    : n(vertices), matrix(vertices, std::vector<int>(vertices, NO_EDGE)) {}

void GraphMatrix::addEdge(int u, int v, int weight) {
    // zakladamy ze indeksy sa poprawne
    matrix[u][v] = weight;
}

int GraphMatrix::vertexCount() const {
    return n;
}

bool GraphMatrix::hasEdge(int u, int v) const {
    return matrix[u][v] != NO_EDGE;
}

int GraphMatrix::getWeight(int u, int v) const {
    return matrix[u][v];
}

std::vector<std::pair<int,int>> GraphMatrix::neighbors(int v) const {
    // przejscie po calym wierszu - O(V)
    std::vector<std::pair<int,int>> result;
    for (int j = 0; j < n; j++) {
        if (matrix[v][j] != NO_EDGE) {
            result.push_back({j, matrix[v][j]});
        }
    }
    return result;
}

void GraphMatrix::print() const {
    std::cout << "Macierz sasiedztwa (" << n << " x " << n << "):\n";
    std::cout << "     ";
    for (int j = 0; j < n; j++) std::cout << std::setw(4) << j;
    std::cout << "\n";
    for (int i = 0; i < n; i++) {
        std::cout << std::setw(4) << i << " ";
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == NO_EDGE) std::cout << std::setw(4) << ".";
            else std::cout << std::setw(4) << matrix[i][j];
        }
        std::cout << "\n";
    }
}
