#include "GraphList.h"
#include <iostream>

GraphList::GraphList(int vertices) : n(vertices), adj(vertices) {}

void GraphList::addEdge(int u, int v, int weight) {
    adj[u].push_back({v, weight});
}

int GraphList::vertexCount() const {
    return n;
}

bool GraphList::hasEdge(int u, int v) const {
    // pelne przejscie listy - O(deg(u))
    for (const auto& p : adj[u]) {
        if (p.first == v) return true;
    }
    return false;
}

int GraphList::getWeight(int u, int v) const {
    for (const auto& p : adj[u]) {
        if (p.first == v) return p.second;
    }
    return NO_EDGE;
}

std::vector<std::pair<int,int>> GraphList::neighbors(int v) const {
    // zwracamy kopie listy sasiadow - jednolicie z reprezentacja macierzowa
    return adj[v];
}

void GraphList::print() const {
    std::cout << "Lista sasiedztwa (" << n << " wierzcholkow):\n";
    for (int i = 0; i < n; i++) {
        std::cout << "  " << i << " -> [";
        for (size_t k = 0; k < adj[i].size(); k++) {
            if (k > 0) std::cout << ", ";
            std::cout << "(" << adj[i][k].first << ", w=" << adj[i][k].second << ")";
        }
        std::cout << "]\n";
    }
}
