#ifndef CACHE_LRUCACHE_H
#define CACHE_LRUCACHE_H

#include <unordered_map>
#include <utility>
#include <list>
#include <chrono>
#include "ICache.h"


class LRUCache : public ICache {
    public:

    // Копировать нельзя: в мапе лежат итераторы на узлы своего списка,
    // и у копии они указывали бы в список оригинала.
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    // size: максимальное число записей. При нуле кэш ничего не хранит.
    LRUCache(size_t size, std::chrono::milliseconds ttl = std::chrono::milliseconds(0));

    // Кладёт пару (key, value) и делает её самой свежей.
    // Если кэш полон, а ключ новый, вытесняет самую давнюю запись.
    void put(long long key, long long value) override;

    // Значение по ключу или std::nullopt. Найденная запись становится самой свежей.
    std::optional<long long> get(long long key) override;

    // То же, что get(key).
    std::optional<long long> operator[](long long key) override;

    private:

    struct Entry {
        long long key;
        long long value;
        std::chrono::steady_clock::time_point expiresAt;
    };

    using EntryList = std::list<Entry>;
    size_t capacity;     // максимум записей в кэше
    std::chrono::milliseconds ttl;
    EntryList lst;      // записи от самой свежей (начало) до самой давней (конец)

    // ключ -> итератор на запись в списке: поиск и перестановка без обхода списка
    std::unordered_map<long long, EntryList::iterator> unMap;
};

#endif //CACHE_LRUCACHE_H
