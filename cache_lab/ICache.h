#ifndef CACHE_ICACHE_H
#define CACHE_ICACHE_H
#include <optional>

// Общий интерфейс кэша: пары "ключ -> значение" ограниченной вместимости.
// Как именно выбирается запись для вытеснения, решает конкретная реализация.
class ICache {
public:
    // Кладёт пару в кэш. Если ключ уже есть, обновляет значение.
    // Если кэш полон, вытесняет одну запись.
    virtual void put(long long key, long long value) = 0;

    // Возвращает значение по ключу или std::nullopt, если ключа нет.
    // Успешное обращение считается использованием записи.
    virtual std::optional<long long> get(long long key) = 0;

    // То же самое, что get(key), но в записи cache[key].
    virtual std::optional<long long> operator[](long long key) = 0;

    // Виртуальный, чтобы удаление через указатель на интерфейс
    // корректно вызывало деструктор настоящего кэша.
    virtual ~ICache() = default;
};

#endif //CACHE_ICACHE_H
