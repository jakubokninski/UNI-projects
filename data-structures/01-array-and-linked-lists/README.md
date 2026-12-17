# Dynamic array and linked lists

Own C++ implementations of three list structures:

- **ArrayList**: a dynamic array that doubles its capacity when full,
- **SinglyLinkedList** with head and tail pointers,
- **DoublyLinkedList**, which walks from the closer end when accessing by index.

A console menu allows manual testing, and a benchmark measures adding, removing and searching at the front, back and a random position for sizes from 5,000 to 100,000 elements.

**Findings:** the dynamic array is slow at inserting at the front, because it shifts all *n* elements. The singly linked list removes its last element in O(n), because it must find the previous node. The doubly linked list was the most balanced of the three.

## Files

- `ArrayList.*, SinglyLinkedList.*, DoublyLinkedList.*`: the data structures
- `Benchmark.*`: timing experiments, saved to `results.csv`
- `Menu.*, Main.cpp`: interactive console menu
- `data.txt`: sample input
- `report.pdf`: report (Polish)

## How to run

```bash
g++ -std=c++17 -O2 *.cpp -o app
./app
```
