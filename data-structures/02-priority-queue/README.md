# Max priority queue

A max priority queue implemented in C++ on two structures:

- a **binary max-heap** stored in a dynamic array,
- a **sorted singly linked list**.

Benchmarked operations: `insert`, `extract_max`, `peek`, `modify_key` and `return_size`, for queue sizes from 5,000 to 100,000.

**Findings:** the measurements match theory. The heap gives O(log n) `insert` and `extract_max`, while the list pays O(n) when it extracts the maximum. At N = 100,000 the heap's `extract_max` is about three orders of magnitude faster.

## Files

- `MaxHeap.*`: binary heap
- `SinglyLinkedListPQ.*`: linked-list queue
- `PriorityQueueItem.hpp`: element with a priority
- `Benchmark.*`: timing experiments
- `Menu.*, main.cpp`: console menu
- `report.pdf`: report with charts and tables (Polish)

## How to run

```bash
g++ -std=c++17 -O2 *.cpp -o app
./app
```
