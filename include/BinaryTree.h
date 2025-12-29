#pragma once
#include <vector>

class BinaryTree {
public:
    struct Node {
        int value;
        Node* left;
        Node* right;

        Node(const int value) : value(value), left(nullptr), right(nullptr) {}
    };

    Node* root;

    BinaryTree();
    ~BinaryTree() = default;

    void BuildFromArray(const std::vector<int>& values);

    static void InsertNode(Node*& node, int value);
    int countLevels(const Node* node) const;
    int countDiameter(const Node* node, int& diameter) const;
    bool checkBalanced(const Node* node, int& height) const;
};