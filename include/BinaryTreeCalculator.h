#pragma once
#include "BinaryTree.h"

class BinaryTreeCalculator {
public:
    BinaryTreeCalculator() = default;
    ~BinaryTreeCalculator() = default;

    int getLevelsCount() const;
    int GetLongestBranchLength() const;
    int getDiameter() const;
    bool IsBalanced() const;

private:
    BinaryTree binaryTree_;
};