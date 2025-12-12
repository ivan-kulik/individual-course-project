add_executable(${PROJECT_NAME}
        main.cpp
        AppCalculator.cpp
        AppCalculator.h
)

target_link_libraries(${PROJECT_NAME}
        PUBLIC
            spdlog::spdlog
)

target_compile_definitions(${PROJECT_NAME}
        PRIVATE
            SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE)
