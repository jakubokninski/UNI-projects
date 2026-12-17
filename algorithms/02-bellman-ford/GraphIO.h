#ifndef GRAPH_IO_H
#define GRAPH_IO_H

#include "Graph.h"
#include <string>
#include <memory>

// wynik wczytania - zawiera typ reprezentacji i obiekt grafu
enum class Representation { Matrix, List };

// wczytuje graf z pliku tekstowego
// format: pierwsza linia "V E", potem E linii "u v waga"
// zwraca true w przypadku sukcesu
bool loadFromFile(const std::string& filename, std::unique_ptr<Graph>& graph, Representation repr);

#endif
