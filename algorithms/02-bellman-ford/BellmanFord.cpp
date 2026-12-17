#include "BellmanFord.h"
#include <limits>

// nieskonczonosc - duza wartosc, ale nie LLONG_MAX, zeby nie bylo overflow przy dodawaniu wagi
static constexpr long long INF = std::numeric_limits<long long>::max() / 2;

BellmanFordResult bellmanFord(const Graph& graph, int source) {
    int n = graph.vertexCount();
    std::vector<long long> dist(n, INF);
    std::vector<int> prev(n, -1);
    dist[source] = 0;

    // V-1 iteracji relaksacji wszystkich krawedzi
    for (int i = 0; i < n - 1; i++) {
        for (int u = 0; u < n; u++) {
            if (dist[u] == INF) continue;
            // pobieramy sasiadow przez interfejs grafu
            // dla macierzy to O(V), dla listy to O(deg(u)) - tu sie rozni czas
            std::vector<std::pair<int,int>> nbrs = graph.neighbors(u);
            for (const auto& edge : nbrs) {
                int v = edge.first;
                int w = edge.second;
                long long newDist = dist[u] + w;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                }
            }
        }
    }

    // dodatkowy przebieg - wykrywanie cyklu ujemnego
    bool negativeCycle = false;
    for (int u = 0; u < n && !negativeCycle; u++) {
        if (dist[u] == INF) continue;
        std::vector<std::pair<int,int>> nbrs = graph.neighbors(u);
        for (const auto& edge : nbrs) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                negativeCycle = true;
                break;
            }
        }
    }

    return {dist, prev, negativeCycle};
}
