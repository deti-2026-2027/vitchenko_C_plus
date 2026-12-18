#ifndef CACHE_CONSOLEINPUT_H
#define CACHE_CONSOLEINPUT_H

#include <memory>
#include "ICache.h"

// Спрашивает у пользователя тип кэша, размер и срок жизни записей и возвращает созданный кэш
std::unique_ptr<ICache> askCache();

#endif //CACHE_CONSOLEINPUT_H
