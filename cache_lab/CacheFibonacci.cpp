#include "CacheFibonacci.h"
#include "fibonacci.h"

CacheFibonacci::CacheFibonacci(ICache& cache) : cache_(cache) {
}

long long CacheFibonacci::hits() const {
    return hits_;
}

long long CacheFibonacci::misses() const {
    return misses_;
}

bool CacheFibonacci::lastWasHit() const {
    return lastWasHit_;
}

long long CacheFibonacci::compute(long long n) {
    // Сначала спрашиваем кэш: если ответ уже есть, выводим.
    // Промах: считаем и запоминаем для следующих запросов.
    auto cache_value = cache_.get(n);

    if (cache_value != std::nullopt) {

        hits_++;
        lastWasHit_ = true;

        return *cache_value;
    }
    else {

        misses_++;
        lastWasHit_ = false;
        long long fib = fibonacci(n);
        cache_.put(n,fib);

        return fib;
    }
}