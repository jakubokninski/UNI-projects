#include "GraphGenerator.h"
#include <random>
#include <algorithm>
#include <cmath>

void GraphGenerator::fill(Graph& graph, double density, int minWeight, int maxWeight, unsigned seed) {
    int V = graph.vertexCount();
    if (V < 2) return;

    // maksymalna liczba krawedzi w grafie skierowanym bez petli wlasnych
    long long maxEdges = static_cast<long long>(V) * (V - 1);
    if (density < 0.0) density = 0.0;
    if (density > 1.0) density = 1.0;
    long long targetEdges = static_cast<long long>(std::round(density * maxEdges));

    // wygeneruj wszystkie mozliwe pary (u, v), u != v
    std::vector<std::pair<int,int>> allPairs;
    allPairs.reserve(maxEdges);
    for (int u = 0; u < V; u++) {
        for (int v = 0; v < V; v++) {
            if (u != v) allPairs.push_back({u, v});
        }
    }

    std::mt19937 rng(seed);
    std::shuffle(allPairs.begin(), allPairs.end(), rng);

    std::uniform_int_distribution<int> weightDist(minWeight, maxWeight);
    for (long long i = 0; i < targetEdges; i++) {
        int u = allPairs[i].first;
        int v = allPairs[i].second;
        int w = weightDist(rng);
        graph.addEdge(u, v, w);
    }
}
