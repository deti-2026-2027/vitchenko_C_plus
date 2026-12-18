#include "LRUCache.h"
#include <unordered_map>
#include <utility>
#include <list>

LRUCache::LRUCache(size_t size, std::chrono::milliseconds timeToLive) {
    capacity = size;
    ttl = timeToLive;
}

void LRUCache::put(long long key, long long value) {

    if (capacity == 0)
        return;

    // Ключ уже есть: обновляем значение и делаем запись самой свежей
    if (unMap.find(key) != unMap.end()) {
        auto it = unMap.find(key);
        it->second->value = value;
        it->second->expiresAt = std::chrono::steady_clock::now() + ttl;
        lst.splice(lst.begin(), lst, it->second);
        return;
    }

    // Кэш полон: вытесняем самую давнюю запись (в конце списка).
    if (capacity == lst.size()) {
        long long deleteKey = lst.back().key;
        unMap.erase(deleteKey);
        lst.pop_back();
    }

    lst.push_front({key, value, std::chrono::steady_clock::now() + ttl});
    unMap[key] = lst.begin();
}

    // то же самое, что и cache.get(key) только вызывается cache[key]
std::optional<long long> LRUCache::operator[](long long key) {
    return get(key);
}


std::optional<long long> LRUCache::get(long long key) {
    // ищем по ключу запись
    auto it = unMap.find(key);
    auto now = std::chrono::steady_clock::now();
    if (it == unMap.end())
        return std::nullopt;

    if (ttl.count() > 0 && now >= it->second->expiresAt) {
        lst.erase(it->second);
        unMap.erase(it);
        return std::nullopt;
    }
      // если находим: делаем эту запись самой свежей
    lst.splice(lst.begin(), lst, it->second);
    return it->second->value;
}