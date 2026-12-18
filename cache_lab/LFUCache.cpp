#include "LFUCache.h"

LFUCache::LFUCache(size_t size, std::chrono::milliseconds timeToLive) {
    capacity = size;
    tick = 0;   // tick начинаем с нуля: это счётчик "условного времени".
    ttl = timeToLive;
}

std::optional<long long> LFUCache::get(long long key) {
    auto it = unMap.find(key);
    auto now = std::chrono::steady_clock::now();
    if (it == unMap.end())
        return std::nullopt;

    if (ttl.count() > 0 && now >= it->second.expiresAt) {
        unMap.erase(key);
        return std::nullopt;
    }

    tick++;     // Успешный get тоже использование: обновляем счётчик и время.
    it->second.number_of_usage++;
    it->second.time_of_last_usage = tick;
    return it->second.value;
}

std::optional<long long> LFUCache::operator[](long long key) {
    return get(key);
}

void LFUCache::put(long long key, long long value) {
    if (capacity == 0)
        return;

    tick++;     // Любая операция сдвигает "время" на единицу.
    auto it = unMap.find(key);
    if (it != unMap.end()) {
        it->second.number_of_usage++;
        it->second.time_of_last_usage = tick;
        it->second.value = value;
        it->second.expiresAt = std::chrono::steady_clock::now() + ttl;
        return;
    }

    // Кэш полон: ищем жертву с минимальным счётчиком использований,
    // а при равных счётчиках с наименьшим tick (использована давнее всех).
    if (capacity == unMap.size()) {
        auto victim = unMap.begin();

        for (auto current = unMap.begin(); current != unMap.end(); ++current) {

            if (victim->second.number_of_usage > current->second.number_of_usage
                || (victim->second.number_of_usage == current->second.number_of_usage
                && victim->second.time_of_last_usage > current->second.time_of_last_usage))
                victim = current;

        }
        unMap.erase(victim);
    }
    // Новая запись: одно использование, последний раз использована сейчас.
    unMap[key] = {value, 1, tick, std::chrono::steady_clock::now() + ttl};
    return;
}