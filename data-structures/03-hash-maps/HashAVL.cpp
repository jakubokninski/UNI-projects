// Author: Jakub Okniński
#include "HashAVL.hpp"

HashAVL::HashAVL(int initial_capacity) : size(0), capacity(initial_capacity) {
    table.assign(capacity, nullptr);
}

HashAVL::~HashAVL() {
    for (int i = 0; i < capacity; ++i) {
        freeAVL(table[i]);
    }
}

void HashAVL::freeAVL(AVLNode* node) {
    if (node) {
        freeAVL(node->left);
        freeAVL(node->right);
        delete node;
    }
}

int HashAVL::hash(int key) const {
    int h = key % capacity;
    return h < 0 ? h + capacity : h;
}

int HashAVL::getHeight(AVLNode* n) {
    return n ? n->height : 0;
}

int HashAVL::getBalance(AVLNode* n) {
    return n ? getHeight(n->left) - getHeight(n->right) : 0;
}

HashAVL::AVLNode* HashAVL::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

HashAVL::AVLNode* HashAVL::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

HashAVL::AVLNode* HashAVL::insertAVL(AVLNode* node, int key, int value, bool& isNew) {
    if (!node) {
        isNew = true;
        return new AVLNode(key, value);
    }
    if (key < node->key)
        node->left = insertAVL(node->left, key, value, isNew);
    else if (key > node->key)
        node->right = insertAVL(node->right, key, value, isNew);
    else {
        node->value = value;
        return node;
    }

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key) return rightRotate(node);
    if (balance < -1 && key > node->right->key) return leftRotate(node);
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

HashAVL::AVLNode* HashAVL::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != nullptr) current = current->left;
    return current;
}

HashAVL::AVLNode* HashAVL::removeAVL(AVLNode* root, int key, bool& isDeleted) {
    if (!root) return root;

    if (key < root->key)
        root->left = removeAVL(root->left, key, isDeleted);
    else if (key > root->key)
        root->right = removeAVL(root->right, key, isDeleted);
    else {
        isDeleted = true;
        if (!root->left || !root->right) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = nullptr;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            AVLNode* temp = minValueNode(root->right);
            root->key = temp->key;
            root->value = temp->value;
            root->right = removeAVL(root->right, temp->key, isDeleted);
        }
    }

    if (!root) return root;

    root->height = 1 + std::max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void HashAVL::rehashAVL(AVLNode* node) {
    if (node) {
        rehashAVL(node->left);
        rehashAVL(node->right);
        insert(node->key, node->value);
    }
}

void HashAVL::resize() {
    int old_capacity = capacity;
    capacity *= 2;
    std::vector<AVLNode*> old_table = table;
    table.assign(capacity, nullptr);
    size = 0;

    for (int i = 0; i < old_capacity; ++i) {
        rehashAVL(old_table[i]);
        freeAVL(old_table[i]);
    }
}

void HashAVL::insert(int key, int value) {
    if (size >= capacity) resize();
    int idx = hash(key);
    bool isNew = false;
    table[idx] = insertAVL(table[idx], key, value, isNew);
    if (isNew) size++;
}

void HashAVL::remove(int key) {
    int idx = hash(key);
    bool isDeleted = false;
    table[idx] = removeAVL(table[idx], key, isDeleted);
    if (isDeleted) size--;
}