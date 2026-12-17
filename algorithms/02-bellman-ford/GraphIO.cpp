#include "GraphIO.h"
#include "GraphMatrix.h"
#include "GraphList.h"
#include <fstream>
#include <iostream>

bool loadFromFile(const std::string& filename, std::unique_ptr<Graph>& graph, Representation repr) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Nie udalo sie otworzyc pliku: " << filename << "\n";
        return false;
    }

    int V, E;
    if (!(in >> V >> E)) {
        std::cerr << "Bledny format pliku - oczekiwane: V E\n";
        return false;
    }
    if (V <= 0) {
        std::cerr << "Bledna liczba wierzcholkow: " << V << "\n";
        return false;
    }

    if (repr == Representation::Matrix) {
        graph = std::make_unique<GraphMatrix>(V);
    } else {
        graph = std::make_unique<GraphList>(V);
    }

    for (int i = 0; i < E; i++) {
        int u, v, w;
        if (!(in >> u >> v >> w)) {
            std::cerr << "Bledny format krawedzi w linii " << (i + 2) << "\n";
            return false;
        }
        if (u < 0 || u >= V || v < 0 || v >= V) {
            std::cerr << "Krawedz poza zakresem: " << u << "->" << v << "\n";
            return false;
        }
        graph->addEdge(u, v, w);
    }

    return true;
}
