#ifndef STRUCTURES_HPP
#define STRUCTURES_HPP

#include <iostream>
#include <algorithm>

// Interfejs dla słowników
class IDictionary {
public:
    virtual ~IDictionary() = default;
    virtual void insert(int key, int value) = 0;
    virtual void remove(int key) = 0;
};

// --- WARIANT 1: Liniówka (Adresowanie otwarte) ---
class HashLinear : public IDictionary {
    struct Entry {
        int key, value;
        bool isOccupied = false;
        bool isDeleted = false; // Leniwe usuwanie
    };
    Entry* table;
    int capacity;

    int hash(int key) { return std::abs(key) % capacity; }

public:
    HashLinear(int cap = 100000) : capacity(cap) {
        table = new Entry[capacity]; // Dynamiczna alokacja
    }
    ~HashLinear() { delete[] table; }

    void insert(int key, int value) override {
        int idx = hash(key);
        while (table[idx].isOccupied && !table[idx].isDeleted && table[idx].key != key) {
            idx = (idx + 1) % capacity;
        }
        table[idx].key = key;
        table[idx].value = value;
        table[idx].isOccupied = true;
        table[idx].isDeleted = false;
    }

    void remove(int key) override {
        int idx = hash(key);
        while (table[idx].isOccupied) {
            if (table[idx].key == key && !table[idx].isDeleted) {
                table[idx].isDeleted = true; // Zaznaczamy jako trupa
                return;
            }
            idx = (idx + 1) % capacity;
        }
    }
};

// --- WARIANT 2: Łańcuchy na zwykłej liście ---
class HashList : public IDictionary {
    struct Node {
        int key, value;
        Node* next;
        Node(int k, int v) : key(k), value(v), next(nullptr) {}
    };
    Node** table;
    int capacity;

    int hash(int key) { return std::abs(key) % capacity; }

public:
    HashList(int cap = 10000) : capacity(cap) {
        table = new Node*[capacity](); // Zerujemy wskaźniki
    }
    ~HashList() {
        for (int i = 0; i < capacity; ++i) {
            Node* curr = table[i];
            while (curr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] table;
    }

    void insert(int key, int value) override {
        int idx = hash(key);
        Node* curr = table[idx];
        while (curr) {
            if (curr->key == key) { curr->value = value; return; }
            curr = curr->next;
        }
        Node* newNode = new Node(key, value);
        newNode->next = table[idx]; // Wrzucamy na początek
        table[idx] = newNode;
    }

    void remove(int key) override {
        int idx = hash(key);
        Node* curr = table[idx];
        Node* prev = nullptr;
        while (curr) {
            if (curr->key == key) {
                if (prev) prev->next = curr->next;
                else table[idx] = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }
};

// --- WARIANT 3: Łańcuchy z drzewem AVL ---
class HashAVL : public IDictionary {
    struct AVLNode {
        int key, value, height;
        AVLNode *left, *right;
        AVLNode(int k, int v) : key(k), value(v), height(1), left(nullptr), right(nullptr) {}
    };
    
    AVLNode** table;
    int capacity;

    int hash(int key) { return std::abs(key) % capacity; }
    int height(AVLNode* N) { return N ? N->height : 0; }
    int getBalance(AVLNode* N) { return N ? height(N->left) - height(N->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = std::max(height(y->left), height(y->right)) + 1;
        x->height = std::max(height(x->left), height(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = std::max(height(x->left), height(x->right)) + 1;
        y->height = std::max(height(y->left), height(y->right)) + 1;
        return y;
    }

    AVLNode* insertAVL(AVLNode* node, int key, int value) {
        if (!node) return new AVLNode(key, value);
        if (key < node->key) node->left = insertAVL(node->left, key, value);
        else if (key > node->key) node->right = insertAVL(node->right, key, value);
        else { node->value = value; return node; }

        node->height = 1 + std::max(height(node->left), height(node->right));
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

    AVLNode* minValueNode(AVLNode* node) {
        AVLNode* curr = node;
        while (curr->left) curr = curr->left;
        return curr;
    }

    AVLNode* removeAVL(AVLNode* root, int key) {
        if (!root) return root;
        if (key < root->key) root->left = removeAVL(root->left, key);
        else if (key > root->key) root->right = removeAVL(root->right, key);
        else {
            if (!root->left || !root->right) {
                AVLNode* temp = root->left ? root->left : root->right;
                if (!temp) { temp = root; root = nullptr; }
                else *root = *temp;
                delete temp;
            } else {
                AVLNode* temp = minValueNode(root->right);
                root->key = temp->key;
                root->value = temp->value;
                root->right = removeAVL(root->right, temp->key);
            }
        }
        if (!root) return root;

        root->height = 1 + std::max(height(root->left), height(root->right));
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

    void clearTree(AVLNode* root) {
        if (root) {
            clearTree(root->left);
            clearTree(root->right);
            delete root;
        }
    }

public:
    HashAVL(int cap = 1000) : capacity(cap) {
        table = new AVLNode*[capacity](); 
    }
    ~HashAVL() {
        for (int i = 0; i < capacity; ++i) clearTree(table[i]);
        delete[] table;
    }

    void insert(int key, int value) override { table[hash(key)] = insertAVL(table[hash(key)], key, value); }
    void remove(int key) override { table[hash(key)] = removeAVL(table[hash(key)], key); }
};

#endif // STRUCTURES_V2_HPP