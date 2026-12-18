cmake_minimum_required(VERSION 4.3)
project(Cache)

set(CMAKE_CXX_STANDARD 17)

add_library(cache_lib STATIC
        fibonacci.cpp
        LRUCache.cpp
        LFUCache.cpp
        CacheFibonacci.cpp)
target_include_directories(cache_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Cache main.cpp
        ConsoleInput.h
        ConsoleInput.cpp)

target_link_libraries(Cache PRIVATE cache_lib)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(cache_tests tests/lru_tests.cpp
        tests/lfu_tests.cpp
        tests/fibonacci_tests.cpp)
target_link_libraries(cache_tests PRIVATE cache_lib GTest::gtest_main)

add_executable(cache_bench bench/bench.cpp)
target_link_libraries(cache_bench PRIVATE cache_lib)