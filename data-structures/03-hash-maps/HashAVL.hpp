// Author: Jakub Okniński
#ifndef HASH_AVL_HPP
#define HASH_AVL_HPP

#include <vector>

class HashAVL {
private:
    struct AVLNode {
        int key;
        int value;
        int height;
        AVLNode* left;
        AVLNode* right;
        AVLNode(int k, int v) : key(k), value(v), height(1), left(nullptr), right(nullptr) {}
    };

    std::vector<AVLNode*> table;
    int size;
    int capacity;

    int hash(int key) const;
    void resize();
    
    int getHeight(AVLNode* n);
    int getBalance(AVLNode* n);
    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);
    
    AVLNode* insertAVL(AVLNode* node, int key, int value, bool& isNew);
    AVLNode* minValueNode(AVLNode* node);
    AVLNode* removeAVL(AVLNode* root, int key, bool& isDeleted);
    void freeAVL(AVLNode* node);
    void rehashAVL(AVLNode* node);

public:
    HashAVL(int initial_capacity = 16);
    ~HashAVL();
    void insert(int key, int value);
    void remove(int key);
};

#endif