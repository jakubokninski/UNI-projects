#ifndef BELLMAN_FORD_H
#define BELLMAN_FORD_H

#include "Graph.h"
#include <vector>

// wynik algorytmu Bellmana-Forda
struct BellmanFordResult {
    std::vector<long long> distance;   // odleglosc od zrodla (long long zapobiega overflow)
    std::vector<int> previous;          // poprzednik na sciezce
    bool hasNegativeCycle;              // czy wykryto cykl ujemny
};

// Bellman-Ford na interfejsie Graph - dziala dla obu reprezentacji
BellmanFordResult bellmanFord(const Graph& graph, int source);

#endif
