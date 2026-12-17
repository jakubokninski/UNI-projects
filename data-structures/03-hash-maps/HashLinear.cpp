// Author: Jakub Okniński
#include "HashLinear.hpp"

HashLinear::HashLinear(int initial_capacity) : size(0), capacity(initial_capacity) {
    table.resize(capacity);
}

int HashLinear::hash(int key) const {
    int h = key % capacity;
    return h < 0 ? h + capacity : h;
}

void HashLinear::resize() {
    int old_capacity = capacity;
    capacity *= 2;
    std::vector<Entry> old_table = table;
    table.assign(capacity, Entry());
    size = 0;

    for (int i = 0; i < old_capacity; ++i) {
        if (old_table[i].state == OCCUPIED) {
            insert(old_table[i].key, old_table[i].value);
        }
    }
}

void HashLinear::insert(int key, int value) {
    if (size >= 0.7 * capacity) {
        resize();
    }

    int idx = hash(key);
    int first_deleted = -1;

    for (int i = 0; i < capacity; ++i) {
        int probe_idx = (idx + i) % capacity;
        if (table[probe_idx].state == EMPTY) {
            if (first_deleted != -1) probe_idx = first_deleted;
            table[probe_idx].key = key;
            table[probe_idx].value = value;
            table[probe_idx].state = OCCUPIED;
            size++;
            return;
        } else if (table[probe_idx].state == OCCUPIED && table[probe_idx].key == key) {
            table[probe_idx].value = value; // Aktualizacja
            return;
        } else if (table[probe_idx].state == DELETED && first_deleted == -1) {
            first_deleted = probe_idx;
        }
    }
}

void HashLinear::remove(int key) {
    int idx = hash(key);
    for (int i = 0; i < capacity; ++i) {
        int probe_idx = (idx + i) % capacity;
        if (table[probe_idx].state == EMPTY) return;
        if (table[probe_idx].state == OCCUPIED && table[probe_idx].key == key) {
            table[probe_idx].state = DELETED;
            size--;
            return;
        }
    }
}