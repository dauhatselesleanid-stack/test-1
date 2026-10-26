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

void Queue(Node* root, std::ofstream& out) {
    if (!root) return;
    
    out << (*root).key << "\n";
    Queue((*root).left, out);
    Queue((*root).right, out);
}

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");
    
    if (!in.is_open()) return 0;

    Node* root = nullptr;
    int key;
    while (in >> key) {
        root = add(root, key);
    }

    Queue(root, out);
    return 0;
}