#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>

// pojedynczy wynik benchmarku
struct BenchmarkRow {
    std::string algorithm;
    std::string representation;
    int vertices;
    double density;
    double avgTimeUs;
};

// uruchamia pelny benchmark - wynik zapisuje do CSV pod podana sciezka
// jezeli quick = true: mniejszy zestaw parametrow, do walidacji
void runBenchmark(const std::string& csvPath, bool quick);

#endif
