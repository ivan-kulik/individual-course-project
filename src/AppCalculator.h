#pragma once

class AppCalculator {
private:
    static AppCalculator *instance;

    AppCalculator();

public:

    AppCalculator(const AppCalculator &) = delete;
    AppCalculator& operator=(const AppCalculator &) = delete;

    ~AppCalculator();

    static AppCalculator *getInstance();

    static void run(int argc, char *argv[]);

};
