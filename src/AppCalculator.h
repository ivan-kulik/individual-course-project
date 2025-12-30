#pragma once

class AppCalculator {
private:
    static AppCalculator *instance;

    AppCalculator();

    static void showMenu();

    static void runStandardCalculator();

    static void runBinaryTreeCalculator();

    static void runPolynomialMode();

    static bool handleCommandLineArguments(int argc, char* argv[]);

public:
    AppCalculator(const AppCalculator &) = delete;
    AppCalculator& operator=(const AppCalculator &) = delete;

    ~AppCalculator();

    static AppCalculator *getInstance();

    static void run(int argc, char *argv[]);
};
