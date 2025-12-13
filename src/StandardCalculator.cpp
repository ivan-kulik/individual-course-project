#include "StandardCalculator.h"
#include <sstream>
#include <stack>
#include <stdexcept>

bool StandardCalculator::isTokenArithmeticOperator(const std::string& token) {
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "^";
}

bool StandardCalculator::isTokenValidNumericLiteral(const std::string& token) {
    if (token.empty()) {
        return false;
    }
    size_t currentIndex = 0;

    if (token[0] == '-') {
        if (token.size() == 1) {
            return false;
        }
        currentIndex = 1;
    }

    bool decimalPointAlreadySeen = false;

    while(currentIndex < token.size()) {
        char currentChar = token[currentIndex];

        if (currentChar == '.') {
            if (decimalPointAlreadySeen) {
                return false;
            }
            decimalPointAlreadySeen = true;
        }
        else if (!std::isdigit(static_cast<unsigned char>(currentChar))) {
            return false;
        }
        currentIndex++;
    }

    return true;
}

unsigned int StandardCalculator::getTokenPriority(const char token) {
    switch (token) {
        case '(':
        case ')':
            return 0;
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return -1;
    }
}

std::vector<std::string> StandardCalculator::TokenizeInputString(const std::string& expression) {
    std::vector<std::string> tokens;

    size_t currentPosition = 0;
    const size_t expressionLength = expression.length();

    while (currentPosition < expressionLength) {
        char currentChar = expression[currentPosition];

        if (std::isspace(static_cast<unsigned char>(currentChar))) {
            ++currentPosition;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(currentChar))) {
            std::string numberToken;
            bool decimalPointAlreadySeen = false;

            while (currentPosition < expressionLength) {
                char digitOrDot = expression[currentPosition];

                if (std::isdigit(static_cast<unsigned char>(digitOrDot))) {
                    numberToken += digitOrDot;
                }
                else if (digitOrDot == '.') {
                    if (decimalPointAlreadySeen) {
                        throw std::runtime_error("Invalid number format: multiple decimal points");
                    }

                    if (currentPosition + 1 >= expressionLength ||
                        !std::isdigit(static_cast<unsigned char>(expression[currentPosition + 1]))) {

                        throw std::runtime_error("Invalid number format: digit expected after '.'");
                    }

                    decimalPointAlreadySeen = true;
                    numberToken += digitOrDot;
                }
                else {
                    break;
                }
                ++currentPosition;
            }

            tokens.push_back(numberToken);
            continue;
        }

        if (currentChar == '-') {
            const bool isUnaryMinus = tokens.empty() ||
                tokens.back() == "(" ||
                (isTokenArithmeticOperator(tokens.back()) && tokens.back() != "-");

            if (isUnaryMinus) {
                ++currentPosition;

                while (currentPosition < expressionLength &&
                    std::isspace(static_cast<unsigned char>(expression[currentPosition]))) {

                    ++currentPosition;
                }

                if (currentPosition < expressionLength && expression[currentPosition] == '(') {
                    tokens.emplace_back("0");
                    tokens.emplace_back("-");
                    continue;
                }

                std::string negativeNumber = "-";

                if (currentPosition >= expressionLength ||
                    !std::isdigit(static_cast<unsigned char>(expression[currentPosition]))) {

                    throw std::runtime_error("Invalid number format after unary minus");
                }

                bool decimalPointAlreadySeen = false;

                while (currentPosition < expressionLength) {
                    char digitOrDot = expression[currentPosition];

                    if (std::isdigit(static_cast<unsigned char>(digitOrDot))) {
                        negativeNumber += digitOrDot;
                    }
                    else if (digitOrDot == '.') {
                        if (decimalPointAlreadySeen) {
                            throw std::runtime_error("Invalid number format: multiple decimal points");
                        }

                        if (currentPosition + 1 >= expressionLength ||
                            !std::isdigit(static_cast<unsigned char>(expression[currentPosition + 1]))) {

                            throw std::runtime_error("Invalid number format: digit expected after '.'");
                        }
                        decimalPointAlreadySeen = true;
                        negativeNumber += digitOrDot;
                    }
                    else {
                        break;
                    }

                    ++currentPosition;
                }
                tokens.push_back(negativeNumber);
                continue;
            }
        }

        if (getTokenPriority(currentChar) != static_cast<unsigned int>(-1)) {
            tokens.emplace_back(1, currentChar);
            ++currentPosition;
            continue;
        }

        throw std::runtime_error(
            std::string("Invalid character in expression: ") + currentChar
        );
    }
    return tokens;
}

std::vector<std::string> StandardCalculator::FindReversePolishNotation(const std::vector<std::string>& tokens) {
    std::vector<std::string> reversePolishNotation;
    std::stack<char> operatorStack;

    for (const std::string& token : tokens) {
        if (isTokenValidNumericLiteral(token)) {
            reversePolishNotation.push_back(token);
            continue;
        }

        char currentOperator = token[0];

        if (currentOperator == '(') {
            operatorStack.push(currentOperator);
            continue;
        }

        if (currentOperator == ')') {
            while (!operatorStack.empty() && operatorStack.top() != '(') {
                reversePolishNotation.emplace_back(std::string(1, operatorStack.top()));
                operatorStack.pop();
            }

            if (operatorStack.empty()) {
                throw std::runtime_error("Mismatched parentheses");
            }

            operatorStack.pop();
            continue;
        }

        if (isTokenArithmeticOperator(token)) {
            unsigned int currentPriority = getTokenPriority(currentOperator);

            bool isRightAssociative = (currentOperator == '^');

            while (!operatorStack.empty()) {
                char stackOperator = operatorStack.top();

                if (stackOperator == '(') {
                    break;
                }

                unsigned int stackPriority = getTokenPriority(stackOperator);

                bool shouldPop =
                    (!isRightAssociative &&
                     stackPriority >= currentPriority) ||
                    ( isRightAssociative &&
                     stackPriority >  currentPriority);

                if (!shouldPop) {
                    break;
                }

                reversePolishNotation.emplace_back(std::string(1, stackOperator));
                operatorStack.pop();
            }

            operatorStack.push(currentOperator);
            continue;
        }

        throw std::runtime_error("Unknown token: " + token);
    }

    while (!operatorStack.empty()) {
        if (operatorStack.top() == '(') {
            throw std::runtime_error("Mismatched parentheses");
        }

        reversePolishNotation.emplace_back(std::string(1, operatorStack.top()));
        operatorStack.pop();
    }

    return reversePolishNotation;
}

double StandardCalculator::CalculateResultOfReversePolishNotation(
    const std::vector<std::string>& reversePolishNotation)
{
    std::stack<double> operandStack;

    for (const std::string& token : reversePolishNotation) {
        if (isTokenValidNumericLiteral(token)) {
            operandStack.push(std::stod(token));
            continue;
        }

        if (token.size() == 1 && getTokenPriority(token[0]) != static_cast<unsigned int>(-1)) {
            if (operandStack.size() < 2) {
                throw std::runtime_error("Invalid expression: insufficient operands");
            }

            const double rightOperand = operandStack.top();
            operandStack.pop();

            const double leftOperand = operandStack.top();
            operandStack.pop();

            double operationResult = 0.0;

            switch (token[0]) {
                case '+':
                    operationResult = leftOperand + rightOperand;
                    break;
                case '-':
                    operationResult = leftOperand - rightOperand;
                    break;
                case '*':
                    operationResult = leftOperand * rightOperand;
                    break;
                case '/':
                    if (rightOperand == 0.0) {
                        throw std::runtime_error("Division by zero");
                    }
                    operationResult = leftOperand / rightOperand;
                    break;
                case '^':
                    operationResult = std::pow(leftOperand, rightOperand);
                    break;
                default:
                    throw std::logic_error("Unreachable operator in RPN evaluation");
            }

            operandStack.push(operationResult);
            continue;
        }

        throw std::logic_error("Unreachable token in RPN evaluation: " + token);
    }

    if (operandStack.size() != 1) {
        throw std::runtime_error("Invalid expression: too many operands");
    }

    return operandStack.top();
}

double StandardCalculator::CalculateExpression(const std::string& expression) {
    const std::vector<std::string> tokens = TokenizeInputString(expression);
    const std::vector<std::string> reversePolishNotation = FindReversePolishNotation(tokens);

    return CalculateResultOfReversePolishNotation(reversePolishNotation);
}
