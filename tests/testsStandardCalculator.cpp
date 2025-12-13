#include "StandardCalculator.h"
#include <gtest/gtest.h>

static void ASSERT_ALMOST_EQUAL(const double val1, const double val2, const double deviation = 1e-9) {
    ASSERT_NEAR(val1, val2, deviation);
}

TEST(StandardCalculatorTests, BasicOperations) {
    StandardCalculator calc;
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("1 + 2"), 3.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("10 - 3"), 7.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("2 * 3"), 6.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("8 / 2"), 4.0);
}

TEST(StandardCalculatorTests, MultiDigitAndDecimal) {
    StandardCalculator calc;
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("12 + 34"), 46.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("3.5 * 2"), 7.0);
}

TEST(StandardCalculatorTests, ParenthesesAndPrecedence) {
    StandardCalculator calc;
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("3 + 4 * 2 / (1 - 5)"), 3 + 4.0 * 2.0 / (1 - 5));
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("2 * (3 + 4)"), 14.0);
}

TEST(StandardCalculatorTests, UnaryMinus) {
    StandardCalculator calc;
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("-3 + 5"), 2.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("2 * (-3 + 5)"), 4.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("-(2)"), -2.0);
}

TEST(StandardCalculatorTests, PowerOperatorBasic) {
    StandardCalculator calc;
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("2 ^ 3"), 8.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("4 ^ 0.5"), 2.0);
}

TEST(StandardCalculatorTests, PowerRightAssociative) {
    StandardCalculator calc;
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("2 ^ 3 ^ 2"), 512.0);
    ASSERT_ALMOST_EQUAL(calc.CalculateExpression("(2 ^ 3) ^ 2"), 64.0);
}

TEST(StandardCalculatorTests, Errors) {
    StandardCalculator calc;
    EXPECT_THROW(calc.CalculateExpression("10 / 0"), std::runtime_error);
    EXPECT_THROW(calc.CalculateExpression("(1 + 2"), std::runtime_error);
    EXPECT_THROW(calc.CalculateExpression("1 + 2)"), std::runtime_error);
    EXPECT_THROW(calc.CalculateExpression("2 & 3"), std::runtime_error);
    EXPECT_THROW(calc.CalculateExpression("1 +"), std::runtime_error);
    EXPECT_THROW(calc.CalculateExpression("23. + .45"), std::runtime_error);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
