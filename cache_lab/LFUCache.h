#ifndef CACHE_LFUCACHE_H
#define CACHE_LFUCACHE_H

#include "ICache.h"
#include <unordered_map>
#include <chrono>

class LFUCache : public ICache {
public:
    // size: максимальное число записей в кэше. При нуле кэш ничего не хранит.
    LFUCache(size_t size, std::chrono::milliseconds ttl = std::chrono::milliseconds(0));

    // Кладёт пару (key, value). Если ключ уже есть, обновляет значение
    // и считает это использованием. Если кэш полон, а ключ новый,
    // сначала вытесняет одну запись.
    void put(long long key, long long value) override;

    // Возвращает значение по ключу или std::nullopt, если ключа нет.
    // Успешный вызов увеличивает счётчик использований записи.
    std::optional<long long> get(long long key) override;

    // То же самое, что get(key).
    std::optional<long long> operator[](long long key) override;

private:
    // Всё, что кэш знает об одной записи.
    struct Entry {
        long long value;               // само значение
        long long number_of_usage;     // сколько раз запись использовали (put и get)
        long long time_of_last_usage;  // значение tick в момент последнего использования
        std::chrono::steady_clock::time_point expiresAt;
    };

    std::chrono::milliseconds ttl;
    size_t capacity;   // максимум записей в кэше
    // Условное время: растёт на 1 при каждом put и get. Нужно, чтобы при равных
    // счётчиках определить, какую запись использовали давнее (у неё tick меньше).
    long long tick;
    std::unordered_map<long long, Entry> unMap;  // ключ -> запись
};
#endif //CACHE_LFUCACHE_H