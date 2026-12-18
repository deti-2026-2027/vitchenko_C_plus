#include "ConsoleInput.h"
#include "LRUCache.h"
#include "LFUCache.h"
#include <iostream>
#include <string>
#include <chrono>
#include <cstdlib>

// Спрашивает целое число, пока не введут число не меньше minValue.
static long long readNumber(const std::string& prompt, long long minValue) {

    while (true) {

        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line) || line == "q") {
            std::exit(0);
        }
        try {

            size_t pos = 0;
            long long value = std::stoll(line, &pos);
            if (pos != line.size()) {
                std::cout << "это не число" << std::endl;   // прочитана не вся строка: в конце мусор
                continue;
            }

            if (value < minValue) {
                std::cout << "Число должно быть >= " << minValue << "\n";
                continue;
            }

            return value;
        }
        catch (std::exception&) {
            std::cout << "Введите число\n";
        }
    }
}

// Спрашивает тип кэша. Возвращает true, если выбран LFU, иначе false (LRU).
static bool askUseLFU() {

    while (true) {

        std::cout << "Выберите кэш (LRU [0] / LFU [1]): ";

        std::string line;
        if (!std::getline(std::cin, line) || line == "q") {
            std::exit(0);
        }

        if (line == "1")    // выбрано LFU
            return true;

        if (line == "0")    // выбрано LRU
            return false;

        std::cout << "Введите [0] для LRU или [1] для LFU\n";
    }
}

std::unique_ptr<ICache> askCache() {

    bool useLFU = askUseLFU();
    long long size = readNumber("Размер кэша: ", 1);
    long long ttlMs= readNumber("Срок жизни записи в мс (0 = без срока): ", 0);

    std::chrono::milliseconds ttl(ttlMs);

    std::cout << "Кэш: " << (useLFU ? "LFU" : "LRU");
    std::cout << ";   размер: " << size << ";   время жизни записи: " << ttl.count() << " ms\n";

    if (useLFU)
        return std::make_unique<LFUCache>(size, ttl);

    return std::make_unique<LRUCache>(size, ttl);
}