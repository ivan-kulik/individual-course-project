#include <spdlog/spdlog.h>
#include <iostream>
#include "AppCalculator.h"
#include "BinaryTreeCalculator.h"
#include "StandardCalculator.h"
#include "PolynomialCalculator.h"

AppCalculator* AppCalculator::instance = nullptr;

AppCalculator::AppCalculator() = default;

AppCalculator::~AppCalculator() {
    spdlog::trace("AppCalculator destructor called.");
    if (instance)
    {
        delete instance;
    }
}

AppCalculator* AppCalculator::getInstance() {
    spdlog::trace("AppCalculator getInstance() called.");
    if (instance == nullptr)
    {
        instance = new AppCalculator();
    }
    return instance;
}

void AppCalculator::showMenu() {
    std::cout << "\n==============================\n";
    std::cout << "        Calculator Menu       \n";
    std::cout << "==============================\n";
    std::cout << "1. Standard Calculator Mode\n";
    std::cout << "2. Binary Tree Calculator Mode\n";
    std::cout << "3. Polynomial Calculator Mode\n";
    std::cout << "0. Exit\n";
    std::cout << "------------------------------\n";
    std::cout << "Select an option: ";
}

void AppCalculator::runStandardCalculator() {
    StandardCalculator standardCalculator;
    std::string expression;

    std::cout << "\n--- Standard Calculator Mode---\n";
    std::cout << "Enter arithmetic expression. You can use: +, -, *, /, ^, (, ). (empty line to return to menu)\n";

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, expression) || expression.empty()) {
            break;
        }

        try {
            const double result = standardCalculator.CalculateExpression(expression);
            std::cout << result << std::endl;
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << std::endl;
            spdlog::error(fmt::format("Calculation error: {}", ex.what()));
        }
    }
}

void AppCalculator::runBinaryTreeCalculator() {
    std::cout << "\n--- Binary Tree Calculator Mode ---\n";
    std::cout << "Enter integers separated by commas (empty line to return to menu)\n";

    while (true) {
        std::cout << "> ";
        std::string line;
        if (!std::getline(std::cin, line) || line.empty()) {
            break;
        }

        std::vector<int> values;
        std::stringstream ss(line);
        std::string token;

        try {
            while (std::getline(ss, token, ',')) {
                values.push_back(std::stoi(token));
            }
        } catch (const std::exception&) {
            std::cout << "Invalid input format. Please enter integers separated by commas.\n";
            spdlog::warn("BinaryTreeCalculator input parsing error.");
            continue;
        }

        BinaryTreeCalculator binaryTreeCalc;

        binaryTreeCalc.binaryTree.BuildFromArray(values);

        bool backToInput = false;
        bool backToMainMenu = false;

        while (!backToInput && !backToMainMenu) {
            std::cout << "\n==============================\n";
            std::cout << "   Binary Tree Calculator Menu    \n";
            std::cout << "==============================\n";
            std::cout << "1. Levels count\n";
            std::cout << "2. Longest branch length\n";
            std::cout << "3. Tree diameter\n";
            std::cout << "4. Is tree balanced\n";
            std::cout << "5. Enter new numbers (create new binary tree)\n";
            std::cout << "0. Back to main menu\n";
            std::cout << "------------------------------\n";
            std::cout << "Select an option: ";

            int choice;
            std::cin >> choice;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input.\n";
                continue;
            }

            switch (choice) {
                case 1:
                    std::cout << "Levels count: " << binaryTreeCalc.getLevelsCount() << "\n";
                    break;
                case 2:
                    std::cout << "Longest branch length: " << binaryTreeCalc.GetLongestBranchLength() << "\n";
                    break;
                case 3:
                    std::cout << "Tree diameter: " << binaryTreeCalc.getDiameter() << "\n";
                    break;
                case 4:
                    std::cout << "Is tree balanced: "
                              << (binaryTreeCalc.IsBalanced() ? "true" : "false") << "\n";
                    break;
                case 5:
                    backToInput = true;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "\nYou can enter a new set of numbers or press Enter to return to menu.\n";
                    break;
                case 0:
                    backToMainMenu = true;
                    break;
                default:
                    std::cout << "Unknown option.\n";
                    break;
            }
        }
    }
}

void AppCalculator::runPolynomialMode() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n==============================\n";
    std::cout << "    Polynomial Calculator Menu    \n";
    std::cout << "==============================\n";
    std::cout << "1. Find roots\n";
    std::cout << "2. Find min and max on segment\n";
    std::cout << "0. Back to main menu\n";
    std::cout << "------------------------------\n";
    std::cout << "Select an option: ";

    std::string input;
    std::getline(std::cin, input);

    PolynomialCalculator poly(input);

    int op;
    std::cin >> op;

    if (op == 1) {
        auto roots = poly.findRoots();
        for (const auto& r : roots)
            std::cout << r << '\n';
    }
    else if (op == 2) {
        double L, R;
        std::cout << "Enter L and R: ";
        std::cin >> L >> R;

        auto [mn, mx] = poly.findMinOrMaxOnSegment(L, R);
        std::cout << "Minimum: " << mn << '\n';
        std::cout << "Maximum: " << mx << '\n';
    }
}

bool AppCalculator::handleCommandLineArguments(int argc, char* argv[]) {
    if (argc <= 1) {
        return false;
    }

    const std::string firstArgument = argv[1];

    if (firstArgument == "--help") {
        std::cout << "  --help\n";
        std::cout << "  --standard\n";
        std::cout << "  --expr \"expression\"\n";
        std::cout << "  --binary-tree\n";
        std::cout << "  --binary-tree \"a,b,c,...\"\n";
        std::cout << "  --binary-tree \"a,b,c,...\" <function>\n\n";
        std::cout << "Binary tree functions:\n";
        std::cout << "1. getLevelsCount\n";
        std::cout << "2. GetLongestBranchLength\n";
        std::cout << "3. getDiameter\n";
        std::cout << "4. IsBalanced\n";
        return true;
    }

    if (firstArgument == "--standard") {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        runStandardCalculator();
        return true;
    }

    if (firstArgument == "--expr") {
        if (argc < 3) {
            std::cout << "Error: --expr requires an expression argument\n";
            return true;
        }

        try {
            StandardCalculator calculator;
            const double result = calculator.CalculateExpression(argv[2]);
            std::cout << result << std::endl;
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << std::endl;
            spdlog::error(fmt::format("Calculation error: {}", ex.what()));
        }
        return true;
    }

    std::cout << "Unknown command-line argument: " << firstArgument << "\n";
    std::cout << "Use --help to see available options.\n";
    return true;
}

void AppCalculator::run(int argc, char* argv[]) {
    spdlog::info("Launching the calculator...");

    bool isExitRequested = false;

    spdlog::trace(fmt::format("AppCalculator run() called with {} arguments.", argc));
    spdlog::debug(fmt::format("AppCalculator is running with {} arguments.", argc));
    if (handleCommandLineArguments(argc, argv)) {
        spdlog::info("Application finished after processing command-line arguments.");
        return;
    }

    while (!isExitRequested) {
        showMenu();

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            spdlog::warn("Menu input error: non-numeric value.");
            continue;
        }

        switch (choice) {
            case 1:
                spdlog::info("Standard calculator mode selected.");
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                runStandardCalculator();
                break;
            case 2:
                spdlog::info("Binary tree calculator mode selected.");
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                runBinaryTreeCalculator();
                break;
            case 3:
                spdlog::info("Polynomial calculator mode selected.");
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                runPolynomialMode();
                break;
            case 0:
                spdlog::info("Exit selected.");
                isExitRequested = true;
                break;
            default:
                std::cout << "Unknown option. Try again.\n";
                spdlog::warn(fmt::format("Unknown menu option: {}", choice));
                break;
        }
    }

    for (int i = 0; i < argc; ++i) {
        spdlog::debug(fmt::format("Argument {}: {}", i, argv[i]));
    }

    spdlog::info("Shutting down the calculator...");
}
