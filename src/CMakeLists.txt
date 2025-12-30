add_executable(${PROJECT_NAME}
        main.cpp
        AppCalculator.cpp
        AppCalculator.h
)

add_library(lib_StandardCalculator
        StandardCalculator.cpp
)

add_library(lib_BinaryTreeCalculator
        BinaryTreeCalculator.cpp
)

add_library(lib_PolynomialCalculator
        PolynomialCalculator.cpp
)

target_include_directories(lib_StandardCalculator
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
)

target_include_directories(lib_BinaryTreeCalculator
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
)

target_include_directories(lib_PolynomialCalculator
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
)

target_link_libraries(${PROJECT_NAME}
        PUBLIC
            spdlog::spdlog
)

target_compile_definitions(${PROJECT_NAME}
        PRIVATE
            SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE)

target_link_libraries(${PROJECT_NAME}
        PRIVATE
            lib_StandardCalculator
            lib_BinaryTreeCalculator
            lib_PolynomialCalculator
)

target_include_directories(${PROJECT_NAME}
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}
)
