#pragma once
#include "BinaryTree.h"

class BinaryTreeCalculator {
public:
    BinaryTree binaryTree;;

    BinaryTreeCalculator();
    ~BinaryTreeCalculator() = default;

    int getLevelsCount() const;
    int GetLongestBranchLength() const;
    int getDiameter() const;
    bool IsBalanced() const;
};