cmake_minimum_required(VERSION 3.14)
project(lab_4)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Google Test
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

# Main executable
add_executable(lab_4
        src/main.cpp
        src/point.h
        src/figure.h
        src/array.h
        src/square.h
        src/rectangle.h
        src/trapezoid.h
)

# Tests - переименуем в lab4_tests
add_executable(lab4_tests
        tests/test_main.cpp
        tests/test_figures.cpp
        src/point.h
        src/figure.h
        src/array.h
        src/square.h
        src/rectangle.h
        src/trapezoid.h
)

target_link_libraries(lab4_tests gtest_main)

# Добавляем тесты в CTest
include(CTest)
enable_testing()
add_test(NAME Lab4Tests COMMAND lab4_tests)