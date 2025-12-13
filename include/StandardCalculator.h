#pragma once
#include <string>
#include <vector>

class StandardCalculator {
public:
    StandardCalculator() = default;
    ~StandardCalculator() = default;

    static double CalculateExpression(const std::string& expression);

private:
    static bool isTokenArithmeticOperator(const std::string& token);
    static bool isTokenValidNumericLiteral(const std::string& token);

    static unsigned int getTokenPriority(char token);

    static std::vector<std::string> TokenizeInputString(const std::string& expression);

    static std::vector<std::string> FindReversePolishNotation(const std::vector<std::string>& tokens);

    static double CalculateResultOfReversePolishNotation(const std::vector<std::string>& rpn);
};
