#include "BinaryTreeCalculator.h"

int BinaryTreeCalculator::getLevelsCount() const {
    return binaryTree_.countLevels(binaryTree_.root);
}

int BinaryTreeCalculator::GetLongestBranchLength() const {
    return binaryTree_.countLevels(binaryTree_.root);
}

int BinaryTreeCalculator::getDiameter() const {
    int diameter = 0;
    binaryTree_.countDiameter(binaryTree_.root, diameter);
    return diameter;
}

bool BinaryTreeCalculator::IsBalanced() const {
    int height = 0;
    return binaryTree_.checkBalanced(binaryTree_.root, height);
}