// Author: Jakub Okniński
#ifndef HASH_LIST_HPP
#define HASH_LIST_HPP

#include <vector>

class HashList {
private:
    struct Node {
        int key;
        int value;
        Node* next;
        Node(int k, int v) : key(k), value(v), next(nullptr) {}
    };

    std::vector<Node*> table;
    int size;
    int capacity;

    int hash(int key) const;
    void resize();

public:
    HashList(int initial_capacity = 16);
    ~HashList();
    void insert(int key, int value);
    void remove(int key);
};

#endif