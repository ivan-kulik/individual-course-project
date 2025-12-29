#include <gtest/gtest.h>
#include <vector>
#include "BinaryTreeCalculator.h"

static BinaryTreeCalculator createCalculator(const std::vector<int>& values) {
    BinaryTreeCalculator binaryTreeCalc;
    binaryTreeCalc.binaryTree.BuildFromArray(values);
    return binaryTreeCalc;
}


TEST(BinaryTreeCalculatorTests, EmptyTree) {
    const BinaryTreeCalculator calc = createCalculator({});

    EXPECT_EQ(calc.getLevelsCount(), 0);
    EXPECT_EQ(calc.GetLongestBranchLength(), 0);
    EXPECT_EQ(calc.getDiameter(), 0);
    EXPECT_TRUE(calc.IsBalanced());
}


TEST(BinaryTreeCalculatorTests, SingleNodeTree) {
    const BinaryTreeCalculator calc = createCalculator({10});

    EXPECT_EQ(calc.getLevelsCount(), 1);
    EXPECT_EQ(calc.GetLongestBranchLength(), 1);
    EXPECT_EQ(calc.getDiameter(), 1);
    EXPECT_TRUE(calc.IsBalanced());
}


TEST(BinaryTreeCalculatorTests, BalancedTree) {
    const BinaryTreeCalculator calc = createCalculator({4, 2, 6, 1, 3, 5, 7});

    EXPECT_EQ(calc.getLevelsCount(), 3);
    EXPECT_EQ(calc.GetLongestBranchLength(), 3);
    EXPECT_EQ(calc.getDiameter(), 5);
    EXPECT_TRUE(calc.IsBalanced());
}


TEST(BinaryTreeCalculatorTests, UnbalancedTree) {
    const BinaryTreeCalculator calc = createCalculator({1, 2, 3, 4, 5});

    EXPECT_EQ(calc.getLevelsCount(), 5);
    EXPECT_EQ(calc.GetLongestBranchLength(), 5);
    EXPECT_EQ(calc.getDiameter(), 5);
    EXPECT_FALSE(calc.IsBalanced());
}


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}