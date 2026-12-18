#include <gtest/gtest.h>
#include <stdexcept>
#include "fibonacci.h"

TEST(FibonacciTest, BaseCases) {
    EXPECT_EQ(fibonacci(0), 1);
    EXPECT_EQ(fibonacci(1), 1);
}

TEST(FibonacciTest, FirstValues) {
    EXPECT_EQ(fibonacci(2), 2);
    EXPECT_EQ(fibonacci(3), 3);
    EXPECT_EQ(fibonacci(4), 5);
    EXPECT_EQ(fibonacci(5), 8);
}

TEST(FibonacciTest, LargerValues) {
    EXPECT_EQ(fibonacci(10), 89);
    EXPECT_EQ(fibonacci(20), 10946);
    EXPECT_EQ(fibonacci(30), 1346269);
}

TEST(FibonacciTest, NegativeThrows) {
    EXPECT_THROW(fibonacci(-1), std::invalid_argument);
    EXPECT_THROW(fibonacci(-100), std::invalid_argument);
}