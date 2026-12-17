# Hash maps with three collision strategies

Three hash maps (dictionaries) written from scratch in C++:

- **HashLinear**: open addressing with linear probing,
- **HashList**: separate chaining with singly linked lists,
- **HashAVL**: separate chaining with self-balancing AVL trees in each bucket.

The benchmark times series of `insert()` and `remove()` operations for growing N.

**Findings:** open addressing was more than 2 times faster than both chaining variants. With about 1 element per bucket, AVL trees only add balancing overhead. Their advantage is the worst case: if many keys collide in one bucket, lookup stays O(log n) instead of O(n). The total time of N operations grew linearly, which confirms amortised O(1) per operation.

## Files

- `HashLinear.*, HashList.*, HashAVL.*`: the three hash maps
- `main.cpp`: benchmark
- `wyniki_insert.csv, wyniki_remove.csv`: measured times
- `report.pdf`: report (Polish)

## How to run

```bash
g++ -std=c++17 -O2 *.cpp -o app
./app
```
