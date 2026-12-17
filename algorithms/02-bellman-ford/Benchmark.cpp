#include "Benchmark.h"
#include "Graph.h"
#include "GraphMatrix.h"
#include "GraphList.h"
#include "GraphGenerator.h"
#include "BellmanFord.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include <iomanip>

namespace {

// kombinuje parametry w deterministyczny seed
unsigned makeSeed(int V, double density, int iter) {
    unsigned a = static_cast<unsigned>(V);
    unsigned b = static_cast<unsigned>(density * 1000.0);
    unsigned c = static_cast<unsigned>(iter);
    // proste mieszanie
    return a * 2654435761u + b * 40503u + c * 13u + 1u;
}

double benchmarkOne(const std::string& repr, int V, double density, int instances) {
    long long totalNs = 0;
    for (int it = 0; it < instances; it++) {
        // tworzenie grafu poza pomiarem
        std::unique_ptr<Graph> graph;
        if (repr == "matrix") graph = std::make_unique<GraphMatrix>(V);
        else                  graph = std::make_unique<GraphList>(V);

        GraphGenerator::fill(*graph, density, 1, 100, makeSeed(V, density, it));

        // pomiar samego algorytmu
        auto t0 = std::chrono::high_resolution_clock::now();
        BellmanFordResult result = bellmanFord(*graph, 0);
        auto t1 = std::chrono::high_resolution_clock::now();
        // zabezpieczenie przed optymalizatorem (uzyj wyniku)
        if (result.distance[0] < -1) std::cerr << "?\n";

        totalNs += std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count();

        std::cerr << "[V=" << V << ", d=" << std::fixed << std::setprecision(2) << density
                  << ", repr=" << repr << "] " << (it + 1) << "/" << instances << "\r";
    }
    std::cerr << "\n";
    double avgNs = static_cast<double>(totalNs) / instances;
    return avgNs / 1000.0; // mikrosekundy
}

} // namespace

void runBenchmark(const std::string& csvPath, bool quick) {
    std::vector<int> Vs;
    std::vector<double> densities;
    int instances;

    if (quick) {
        Vs = {10, 50, 100};
        densities = {0.25, 0.5, 1.0};
        instances = 5;
    } else {
        Vs = {10, 50, 100, 500, 1000};
        densities = {0.25, 0.5, 0.75, 1.0};
        instances = 100;
    }

    std::vector<std::string> reprs = {"matrix", "list"};
    std::vector<BenchmarkRow> results;

    int total = reprs.size() * Vs.size() * densities.size();
    int done = 0;

    for (const std::string& repr : reprs) {
        for (int V : Vs) {
            for (double d : densities) {
                done++;
                std::cerr << "=== (" << done << "/" << total << ") repr=" << repr
                          << " V=" << V << " d=" << d << " ===\n";
                double avgUs = benchmarkOne(repr, V, d, instances);
                results.push_back({"bellman-ford", repr, V, d, avgUs});
            }
        }
    }

    // zapis CSV - raz na koncu
    std::ofstream out(csvPath);
    if (!out) {
        std::cerr << "Nie udalo sie otworzyc pliku CSV: " << csvPath << "\n";
        return;
    }
    out << "algorithm,representation,vertices,density,avg_time_us\n";
    out << std::fixed << std::setprecision(3);
    for (const BenchmarkRow& r : results) {
        out << r.algorithm << "," << r.representation << "," << r.vertices
            << "," << r.density << "," << r.avgTimeUs << "\n";
    }
    out.close();
    std::cerr << "Zapisano wyniki do: " << csvPath << "\n";
}
