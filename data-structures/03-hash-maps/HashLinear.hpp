// Author: Jakub Okniński
#ifndef HASH_LINEAR_HPP
#define HASH_LINEAR_HPP

#include <vector>

class HashLinear {
private:
    enum State { EMPTY, OCCUPIED, DELETED };
    struct Entry {
        int key;
        int value;
        State state;
        Entry() : state(EMPTY) {}
    };

    std::vector<Entry> table;
    int size;
    int capacity;

    int hash(int key) const;
    void resize();

public:
    HashLinear(int initial_capacity = 16);
    void insert(int key, int value);
    void remove(int key);
};

#endif