cmake_minimum_required(VERSION 3.20)
project(tickforge CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
FetchContent_MakeAvailable(googletest)

add_compile_options(-Wall -Wextra -Wpedantic)
enable_testing()

add_library(tickforge src/order_book.cpp src/reference_book.cpp)
target_include_directories(tickforge PUBLIC include)

add_executable(tests tests/test_book.cpp tests/test_reference.cpp tests/test_random.cpp)
target_link_libraries(tests tickforge GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(tests)