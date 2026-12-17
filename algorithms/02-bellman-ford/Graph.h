#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <utility>

// znacznik braku krawedzi w macierzy
constexpr int NO_EDGE = -1;

// abstrakcyjny interfejs grafu - wspolny dla obu reprezentacji
class Graph {
public:
    virtual ~Graph() = default;

    // dodaje krawedz skierowana u -> v o wadze w
    virtual void addEdge(int u, int v, int weight) = 0;

    // zwraca liczbe wierzcholkow
    virtual int vertexCount() const = 0;

    // sprawdza czy istnieje krawedz u -> v
    virtual bool hasEdge(int u, int v) const = 0;

    // zwraca wage krawedzi u -> v (lub NO_EDGE jesli brak)
    virtual int getWeight(int u, int v) const = 0;

    // zwraca sasiadow wierzcholka v jako wektor par (sasiad, waga)
    virtual std::vector<std::pair<int,int>> neighbors(int v) const = 0;

    // wypisuje graf w czytelnej formie
    virtual void print() const = 0;
};

#endif
