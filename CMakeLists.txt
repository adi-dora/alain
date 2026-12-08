cmake_minimum_required(VERSION 4.4)
project(alain)

set(CMAKE_CXX_STANDARD 23)

add_executable(alain main.cpp
        include/alain/board.h
        src/board.cpp
        include/alain/engine.h
        src/engine.cpp)

target_include_directories(alain PRIVATE include)

# gtest library

include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.18.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(run_tests tests/board.cpp
        tests/board.cpp)
target_link_libraries(run_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
