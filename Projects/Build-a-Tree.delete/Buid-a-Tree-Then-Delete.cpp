#include <iostream>
#include <fstream>

struct Node {
    int key;
    Node* left {nullptr};
    Node* right {nullptr};
    Node(int val) : key(val) {}
};

Node* add(Node* root, int key) {
    if (!root) return new Node(key);
    
    if (key < (*root).key) {
        (*root).left = add((*root).left, key);
    } else if (key > (*root).key) {
        (*root).right = add((*root).right, key);
    }
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (!root) return nullptr;
    if (key < (*root).key) (*root).left = deleteNode((*root).left, key);
    else if (key > (*root).key) (*root).right = deleteNode((*root).right, key);
    else {
        if (!(*root).left) return (*root).right;
        if (!(*root).right) return (*root).left;
        
        Node* min = (*root).right;
        while ((*min).left) min = (*min).left;
        
        (*root).key = (*min).key;
        (*root).right = deleteNode((*root).right, (*min).key);
    }
    return root;
}

void Queue(Node* root, std::ofstream& out) {
    if (!root) return;
    
    out << (*root).key << "\n";
    Queue((*root).left, out);
    Queue((*root).right, out);
}

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    
    int to_delete, key;
    in >> to_delete;

    Node* root = nullptr;
    while (in >> key) root = add(root, key);

    root = deleteNode(root, to_delete);
    Queue(root, out);
}