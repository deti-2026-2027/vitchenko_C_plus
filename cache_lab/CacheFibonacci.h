#ifndef CACHE_CACHEFIBONACCI_H
#define CACHE_CACHEFIBONACCI_H
#include "ICache.h"

// Обёртка над любым ICache: считает числа Фибоначчи, не пересчитывая повторные запросы.
class CacheFibonacci {
public:
    // cache: готовый кэш (LRU, LFU); обёртка им не владеет, он должен жить дольше неё.
    CacheFibonacci(ICache& cache);

    // Возвращает fibonacci(n): из кэша, если есть, иначе считает и кладёт в кэш.
    long long compute(long long n);

    long long hits() const;     // Сколько раз ответ был взят из кэша
    long long misses() const;   // Сколько раз считали ответ
    bool lastWasHit() const;    // Попали ли в последний раз

private:
    ICache& cache_;   // ссылка на кэш, с которым работаем
    long long hits_ = 0;    // счётчик попаданий
    long long misses_ = 0;      // счётчик промахов
    bool lastWasHit_ = false;   // результат последнего compute
};

#endif //CACHE_CACHEFIBONACCI_H
