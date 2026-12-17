# Bellman-Ford on two graph representations

Bellman-Ford shortest paths implemented in C++ on an **adjacency matrix** and an **adjacency list**. It was benchmarked for V = 10, 50, 100, 500 and 1000 vertices and four edge densities (25%, 50%, 75%, 100%).

**Findings:**
- The adjacency list was faster in every configuration. For V = 1000 at 25% density it was about 30 times faster (134 ms vs 4090 ms).
- The list's time grows linearly with density, consistent with O(V·E).
- The matrix behaves like O(V³) regardless of density.

## Files

- `Graph.h`, `GraphMatrix.*`, `GraphList.*`: graph interface and the two representations
- `BellmanFord.*`: the algorithm, including negative-cycle detection
- `GraphGenerator.*`, `GraphIO.*`: random graphs of a given density, loading graphs from a file
- `Benchmark.*`, `main.cpp`: interactive menu, demo and benchmark modes
- `results/`: measured average times in microseconds (`results.csv`: full run; `results_quick.csv`: quick run)
- `report.pdf`: report with charts (Polish)

## How to run

```bash
make                         # builds ./project2 (C++17)
./project2                   # interactive menu
./project2 demo              # small example
./project2 benchmark         # full benchmark -> results/results.csv
./project2 benchmark quick   # shorter run -> results/results_quick.csv
```
