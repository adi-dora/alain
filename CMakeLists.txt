cmake_minimum_required(VERSION 4.4)
project(alain)

set(CMAKE_CXX_STANDARD 23)

add_library(alain src/board.cpp src/engine.cpp
        include/alain/parser.h
        src/parser.cpp)
add_executable(alain_exe main.cpp)

target_include_directories(alain PUBLIC include)

target_link_libraries(alain_exe PRIVATE alain)


# gtest library
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.18.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(run_tests
        tests/board.cpp
        tests/engine.cpp
)
target_link_libraries(run_tests PRIVATE alain GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
