add_executable(tests_StandardCalculator
        testsStandardCalculator.cpp
)

add_executable(tests_BinaryTreeCalculator
        testsBinaryTreeCalculator.cpp
)

target_link_libraries(tests_StandardCalculator
        PRIVATE
            lib_StandardCalculator
            GTest::gtest_main
            spdlog::spdlog
)

target_link_libraries(tests_BinaryTreeCalculator
        PRIVATE
            lib_BinaryTreeCalculator
            GTest::gtest_main
            spdlog::spdlog
)

gtest_discover_tests(tests_StandardCalculator)
gtest_discover_tests(tests_BinaryTreeCalculator)