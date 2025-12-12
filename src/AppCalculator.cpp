#include <spdlog/spdlog.h>
#include "AppCalculator.h"

AppCalculator *AppCalculator::instance = nullptr;

AppCalculator::AppCalculator() = default;

AppCalculator::~AppCalculator() {
    spdlog::trace("AppCalculator destructor called.");
    if (instance)
    {
        delete instance;
    }
}

AppCalculator *AppCalculator::getInstance() {
    spdlog::trace("AppCalculator getInstance() called.");
    if (instance == nullptr)
    {
        instance = new AppCalculator();
    }
    return instance;
}

void AppCalculator::run(int argc, char* argv[]) {
    spdlog::info("Launching the calculator...");

    spdlog::trace(fmt::format("AppCalculator run() called with {} arguments.", argc));

    spdlog::debug(fmt::format("AppCalculator is running with {} arguments.", argc));

    for (int i = 0; i < argc; ++i) {
        spdlog::debug(fmt::format("Argument {}: {}", i, argv[i]));
    }

    spdlog::info("Shutting down the calculator...");
}
