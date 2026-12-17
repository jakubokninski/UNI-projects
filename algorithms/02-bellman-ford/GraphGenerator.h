#ifndef GRAPH_GENERATOR_H
#define GRAPH_GENERATOR_H

#include "Graph.h"

// generator losowych grafow skierowanych o zadanej gestosci
class GraphGenerator {
public:
    // wypelnia istniejacy graf krawedziami zgodnie z gestoscia
    // density w [0.0, 1.0]
    static void fill(Graph& graph, double density, int minWeight = 1, int maxWeight = 100, unsigned seed = 0);
};

#endif
