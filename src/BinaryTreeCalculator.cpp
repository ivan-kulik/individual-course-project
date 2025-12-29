#include "BinaryTreeCalculator.h"
#include "BinaryTree.cpp"

BinaryTreeCalculator::BinaryTreeCalculator() {
    this->binaryTree = BinaryTree();
}

int BinaryTreeCalculator::getLevelsCount() const {
    return binaryTree.countLevels(binaryTree.root);
}

int BinaryTreeCalculator::GetLongestBranchLength() const {
    return binaryTree.countLevels(binaryTree.root);
}

int BinaryTreeCalculator::getDiameter() const {
    int diameter = 0;
    binaryTree.countDiameter(binaryTree.root, diameter);
    return diameter;
}

bool BinaryTreeCalculator::IsBalanced() const {
    int height = 0;
    return binaryTree.checkBalanced(binaryTree.root, height);
}