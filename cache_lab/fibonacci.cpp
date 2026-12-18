#include "fibonacci.h"
#include <stdexcept>

static long long fibonacciUnchecked(long long n) {
    if (n == 0 || n == 1)
        return 1;

    long long fibonacci1 = fibonacciUnchecked(n - 1);
    long long fibonacci2 = fibonacciUnchecked(n - 2);
    return fibonacci1 + fibonacci2;
}

long long fibonacci(long long n) {
    if (n < 0 || n > 45)
        throw std::invalid_argument("n должно быть от 0 до 45");
    return fibonacciUnchecked(n);
}