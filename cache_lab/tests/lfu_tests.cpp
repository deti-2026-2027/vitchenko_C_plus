#include <gtest/gtest.h>
#include "LFUCache.h"
#include <chrono>
#include <thread>

static void ExpectMissing(ICache& cache, long long key) {
    auto result = cache.get(key);
    EXPECT_FALSE(result.has_value()) << "key " << key << " should be missing";
}

static void ExpectValue(ICache& cache, long long key, long long expected) {
    auto result = cache.get(key);
    ASSERT_TRUE(result.has_value()) << "key " << key << " should be present";
    EXPECT_EQ(*result, expected);
}

TEST(LFUCacheTest, MissingKeyReturnsEmpty) {
    LFUCache cache(3);
    ExpectMissing(cache, 1);
}

TEST(LFUCacheTest, EvictsLeastFrequentlyUsed) {
    LFUCache cache(3);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cache.get(1);
    cache.get(1);
    cache.get(2);
    cache.put(4, 40);

    ExpectMissing(cache, 3);
    ExpectValue(cache, 1, 10);
    ExpectValue(cache, 2, 20);
    ExpectValue(cache, 4, 40);
}

TEST(LFUCacheTest, TieEvictsLeastRecentlyUsed) {
    LFUCache cache(3);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cache.get(2);
    cache.put(4, 40);

    ExpectMissing(cache, 1);
    ExpectValue(cache, 2, 20);
    ExpectValue(cache, 3, 30);
    ExpectValue(cache, 4, 40);
}

TEST(LFUCacheTest, UpdateExistingKeyChangesValueAndCountsAsUse) {
    LFUCache cache(3);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cache.put(1, 100);   // ключ 1 теперь использован дважды
    cache.put(4, 40);    // из 2 и 3 (по одному разу) уходит давний, то есть 2

    ExpectMissing(cache, 2);
    ExpectValue(cache, 1, 100);
    ExpectValue(cache, 3, 30);
    ExpectValue(cache, 4, 40);
}

TEST(LFUCacheTest, ZeroCapacityStoresNothing) {
    LFUCache cache(0);
    cache.put(1, 10);
    ExpectMissing(cache, 1);
}

TEST(LFUCacheTest, SquareBracketsWorkLikeGet) {
    LFUCache cache(3);
    cache.put(1, 10);

    auto found = cache[1];
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(*found, 10);
    EXPECT_FALSE(cache[2].has_value());
}

TEST(LFUCacheTest, ExpiredEntryIsGone) {
    LFUCache cache(3, std::chrono::milliseconds(50));
    cache.put(1, 10);
    ExpectValue(cache, 1, 10);       // сразу после put запись живая

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    ExpectMissing(cache, 1);         // через 100 мс срок (50 мс) вышел
}

TEST(LFUCacheTest, NoTtlMeansNoExpiry) {
    LFUCache cache(3);               // ttl по умолчанию 0: срока нет
    cache.put(1, 10);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    ExpectValue(cache, 1, 10);
}