#include "../include/BinaryTree.h"

BinaryTree::BinaryTree() {
    root = nullptr;
}

void BinaryTree::InsertNode(Node*& node, const int value) {
    if (!node) {
        node = new Node(value);
        return;
    }

    if (value < node->value) {
        InsertNode(node->left, value);
    } else {
        InsertNode(node->right, value);
    }
}

void BinaryTree::BuildFromArray(const std::vector<int>& values) {
    for (const int value : values) {
        InsertNode(root, value);
    }
}

int BinaryTree::countLevels(const Node* node) const {
    if (!node) {
        return 0;
    }

    const int leftLevels  = countLevels(node->left);
    const int rightLevels = countLevels(node->right);

    return std::max(leftLevels, rightLevels) + 1;
}

int BinaryTree::countDiameter(const Node* node, int& diameter) const {
    if (!node) {
        return 0;
    }

    const int leftHeight  = countDiameter(node->left, diameter);
    const int rightHeight = countDiameter(node->right, diameter);

    diameter = std::max(diameter, leftHeight + rightHeight + 1);

    return std::max(leftHeight, rightHeight) + 1;
}

bool BinaryTree::checkBalanced(const Node* node, int& height) const {
    if (!node) {
        height = 0;
        return true;
    }

    int leftHeight = 0;
    int rightHeight = 0;

    if (!checkBalanced(node->left, leftHeight)) return false;
    if (!checkBalanced(node->right, rightHeight)) return false;

    height = 1 + std::max(leftHeight, rightHeight);

    return std::abs(leftHeight - rightHeight) <= 1;
}
