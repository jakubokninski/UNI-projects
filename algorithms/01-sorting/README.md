# Sorting algorithms on real data

Quick Sort, Merge Sort and Shell Sort implemented in C++ and compared on a dataset of about 1 million movie ratings (N = 10,000, 100,000, 500,000 and 962,903 records).

**Findings:**
- The first Quick Sort used two-way (Lomuto) partitioning. Because the data has many duplicate ratings, it hit its O(n²) worst case and overflowed the stack. After switching to **three-way partitioning** (less, equal, greater), Quick Sort became the fastest.
- Merge Sort followed its O(n log n) complexity.
- Shell Sort performed close to Merge Sort.

## Files

- `sortowanie.hpp`: the three algorithms
- `main.cpp`: data loading and timing
- `report.pdf`: report (Polish)

## How to run

```bash
g++ -std=c++17 -O2 main.cpp -o sorting
./sorting
```

## Notes

The program reads `projekt2_dane.csv` (columns: index, movie, rating). The 38 MB dataset was provided for the course and is not included here.
