#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "CacheFibonacci.h"
#include "fibonacci.h"
#include "ICache.h"
#include "LFUCache.h"
#include "LRUCache.h"

const size_t kCapacity = 5;   // вместимость каждого кэша
const int kRuns = 3;          // сколько раз повторяем замер

// Серия 1: 70% запросов к "горячим" числам 30..32, остальные к любым из 20..32.
std::vector<long long> makeRequests() {
    std::vector<long long> requests;
    std::mt19937 gen(42);
    std::uniform_int_distribution<int> any(20, 32);
    std::uniform_int_distribution<int> hot(30, 32);
    std::uniform_int_distribution<int> percent(1, 100);

    for (int i = 0; i < 300; i++) {
        int x;
        if (percent(gen) <= 70)
            x = hot(gen);
        else
            x = any(gen);
        requests.push_back(x);
    }
    return requests;
}

// Серия 2: каждый круг это три горячих числа (по 4 запроса подряд),
// затем перебор десяти разных чисел, каждое один раз.
std::vector<long long> makeScanRequests() {
    std::vector<long long> requests;
    while (requests.size() < 300) {
        for (long long hot = 30; hot <= 32; hot++) {
            for (int i = 0; i < 4; i++)
                requests.push_back(hot);
        }
        for (long long n = 20; n <= 29; n++)
            requests.push_back(n);
    }
    return requests;
}

// Замер без кэша: каждый запрос считается заново. Результат в мс.
long long measureNoCache(const std::vector<long long>& requests) {
    auto start = std::chrono::steady_clock::now();
    for (long long n : requests) {
        fibonacci(n);
    }
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

// Замер через обёртку с любым кэшем. Результат в мс.
long long measureWithCache(ICache& cache, const std::vector<long long>& requests) {
    CacheFibonacci calc(cache);
    auto start = std::chrono::steady_clock::now();
    for (long long n : requests) {
        calc.compute(n);
    }
    auto end = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

// Какой процент запросов кэш обслужил сам. Считаем отдельным прогоном,
// чтобы подсчёт не влиял на замер времени. Значение в put не важно
// (нас интересует только, был ли ключ), поэтому кладём само n.
double hitPercent(ICache& cache, const std::vector<long long>& requests) {
    int hits = 0;
    for (long long n : requests) {
        if (cache.get(n).has_value())
            hits++;
        else
            cache.put(n, n);
    }
    return 100.0 * hits / requests.size();
}

// Медиана: середина отсортированного списка. Меньше зависит от случайных скачков времени.
long long median(std::vector<long long> times) {
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

void runBenchmark(const std::string& name, const std::vector<long long>& requests) {
    std::vector<long long> noCacheTimes, lruTimes, lfuTimes;
    for (int i = 0; i < kRuns; i++) {
        noCacheTimes.push_back(measureNoCache(requests));

        LRUCache lru(kCapacity);   // на каждый прогон новый кэш
        lruTimes.push_back(measureWithCache(lru, requests));

        LFUCache lfu(kCapacity);
        lfuTimes.push_back(measureWithCache(lfu, requests));
    }

    LRUCache lruForHits(kCapacity);
    LFUCache lfuForHits(kCapacity);

    std::cout << std::fixed << std::setprecision(1);
    std::cout << name << "\n"
              << "  no cache: " << median(noCacheTimes) << " ms\n"
              << "  LRU(" << kCapacity << "):    " << median(lruTimes) << " ms, hits "
              << hitPercent(lruForHits, requests) << "%\n"
              << "  LFU(" << kCapacity << "):    " << median(lfuTimes) << " ms, hits "
              << hitPercent(lfuForHits, requests) << "%\n\n";
}

int main() {
    runBenchmark("Random requests, hot numbers", makeRequests());
    runBenchmark("Hot numbers mixed with a scan", makeScanRequests());
    return 0;
}