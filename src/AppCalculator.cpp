#include <spdlog/spdlog.h>
#include <iostream>
#include "AppCalculator.h"
#include "../include/StandardCalculator.h"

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
    std::cout << "0. Exit\n";
    std::cout << "------------------------------\n";
    std::cout << "Select an option: ";
}

void AppCalculator::runStandardCalculator() {
    StandardCalculator calculator;
    std::string expression;

    std::cout << "\n--- Standard Calculator Mode---\n";
    std::cout << "Enter arithmetic expression. You can use: +, -, *, /, ^, (, ). (empty line to return to menu)\n";

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, expression) || expression.empty()) {
            break;
        }

        try {
            const double result = calculator.CalculateExpression(expression);
            std::cout << result << std::endl;
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << std::endl;
            spdlog::error(fmt::format("Calculation error: {}", ex.what()));
        }
    }
}

bool AppCalculator::handleCommandLineArguments(int argc, char* argv[]) {
    if (argc <= 1) {
        return false;
    }

    const std::string firstArgument = argv[1];

    if (firstArgument == "--help") {
        std::cout << "Calculator usage:\n";
        std::cout << "  --help                Show this help message\n";
        std::cout << "  --standard            Run standard calculator mode\n";
        std::cout << "  --expr \"expression\"   Calculate expression and exit\n";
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
