include_guard()

include(FetchContent)

if(NOT DEPS_GTEST_TAG)
    set(DEPS_GTEST_TAG v1.14.0 CACHE STRING "googletest version")
endif()
if(NOT DEPS_SPDLOG_TAG)
    set(DEPS_SPDLOG_TAG v1.12.0 CACHE STRING "spdlog version")
endif()


set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_Declare(
        spdlog
        URL https://github.com/gabime/spdlog/archive/refs/tags/v1.14.1.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest spdlog)


enable_testing()
include(GoogleTest)


message(STATUS "Dependencies: googletest=${DEPS_GTEST_TAG}, spdlog=${DEPS_SPDLOG_TAG}")