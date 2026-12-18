#include "CacheFibonacci.h"
#include "ConsoleInput.h"
#include <iostream>
#include <string>
#include <chrono>

int main() {

    auto cache  = askCache();
    CacheFibonacci calc(*cache);

    while (true) {

        std::string line;
        std::cout << "Введите значение n (q для выхода): ";
        if (!std::getline(std::cin, line))
            break;

        try
        {
            if (line == "q")
                break;

            size_t pos = 0;
            long long number = std::stoll(line, &pos);    // может не получиться
            if (pos != line.size()) {
                std::cout << "это не число" << std::endl;   // прочитана не вся строка: в конце мусор
                continue;
            }

            if (number < 0 || number > 45) {
                std::cout << "числа от 0 до 45" << std::endl;
                continue;
            }

            std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

            long long value = calc.compute(number);

            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            std::chrono::duration<double, std::milli> elapsed = end - start;

            std::cout << "fib(" << number << ") = " << value;
            std::cout << (calc.lastWasHit() ? "   [из кэша, " : "   [посчитано, ") << elapsed.count() << " мс]" << std::endl;
        }

        catch (const std::exception&)
        {    // сюда попадём, если не получилось
            std::cout << "это не число" << std::endl;
            continue;
        }
    }
    std::cout << "Попаданий: " << calc.hits() << ",   Промахов: " << calc.misses() << std::endl;
    return 0;
}
