add_executable(tests_StandardCalculator
        testsStandardCalculator.cpp
)

target_link_libraries(tests_StandardCalculator
        PRIVATE
            lib_StandardCalculator
            GTest::gtest_main
            spdlog::spdlog
)

gtest_discover_tests(tests_StandardCalculator)