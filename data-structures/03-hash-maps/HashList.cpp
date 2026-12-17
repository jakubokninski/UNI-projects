// Author: Jakub Okniński
#include "HashList.hpp"

HashList::HashList(int initial_capacity) : size(0), capacity(initial_capacity) {
    table.assign(capacity, nullptr);
}

HashList::~HashList() {
    for (int i = 0; i < capacity; ++i) {
        Node* curr = table[i];
        while (curr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
}

int HashList::hash(int key) const {
    int h = key % capacity;
    return h < 0 ? h + capacity : h;
}

void HashList::resize() {
    int old_capacity = capacity;
    capacity *= 2;
    std::vector<Node*> old_table = table;
    table.assign(capacity, nullptr);
    size = 0;

    for (int i = 0; i < old_capacity; ++i) {
        Node* curr = old_table[i];
        while (curr) {
            insert(curr->key, curr->value);
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
}

void HashList::insert(int key, int value) {
    if (size >= capacity) resize();

    int idx = hash(key);
    Node* curr = table[idx];
    while (curr) {
        if (curr->key == key) {
            curr->value = value;
            return;
        }
        curr = curr->next;
    }
    
    Node* new_node = new Node(key, value);
    new_node->next = table[idx];
    table[idx] = new_node;
    size++;
}

void HashList::remove(int key) {
    int idx = hash(key);
    Node* curr = table[idx];
    Node* prev = nullptr;

    while (curr) {
        if (curr->key == key) {
            if (prev) prev->next = curr->next;
            else table[idx] = curr->next;
            delete curr;
            size--;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}