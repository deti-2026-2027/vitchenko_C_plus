#include <thread>
#include <chrono>
#include <gtest/gtest.h>
#include "LRUCache.h"

TEST(LRUCacheTest, ReturnsStoredValue) {
    LRUCache cache(3);
    cache.put(1, 10);
    auto result = cache.get(1);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, 10);
}

TEST(LRUCacheTest, MissingKeyReturnsEmpty) {
    LRUCache cache(3);
    auto result = cache.get(1);
    EXPECT_FALSE(result.has_value());
}

TEST(LRUCacheTest, EvictsLeastRecentlyUsed) {
    LRUCache cache(3);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    auto result = cache.get(1);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, 10);
    cache.put(4, 40);
    auto result3 = cache.get(3);
    ASSERT_TRUE(result3.has_value());
    EXPECT_EQ(*result3, 30);
    cache.put(5, 50);

    result = cache.get(1);
    EXPECT_FALSE(result.has_value());

    auto result2 = cache.get(2);
    EXPECT_FALSE(result2.has_value());

    result3 = cache.get(3);
    ASSERT_TRUE(result3.has_value());
    EXPECT_EQ(*result3, 30);

    auto result4 = cache.get(4);
    ASSERT_TRUE(result4.has_value());
    EXPECT_EQ(*result4, 40);

    auto result5 = cache.get(5);
    ASSERT_TRUE(result5.has_value());
    EXPECT_EQ(*result5, 50);
}

TEST(LRUCacheTest, UpdateExistingKeyRefreshesItAndChangesValue) {
    LRUCache cache(3);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cache.put(1, 100);
    cache.put(4, 40);
    auto result2 = cache.get(2);
    EXPECT_FALSE(result2.has_value());

    auto result3 = cache.get(3);
    ASSERT_TRUE(result3.has_value());
    EXPECT_EQ(*result3, 30);

    auto result4 = cache.get(4);
    ASSERT_TRUE(result4.has_value());
    EXPECT_EQ(*result4, 40);

    auto result1 = cache.get(1);
    ASSERT_TRUE(result1.has_value());
    EXPECT_EQ(*result1, 100);
}

TEST(LRUCacheTest, ZeroCapacityStoresNothing) {
    LRUCache cache(0);
    cache.put(1, 10);
    EXPECT_FALSE(cache.get(1).has_value());
}

TEST(LRUCacheTest, SquareBracketsWorkLikeGet) {
    LRUCache cache(3);
    cache.put(1, 10);

    auto found = cache[1];
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(*found, 10);
    EXPECT_FALSE(cache[2].has_value());
}

TEST(LRUCacheTest, ExpiredEntryIsGone) {
    LRUCache cache(3, std::chrono::milliseconds(50));
    cache.put(1, 10);
    auto fresh = cache.get(1);
    ASSERT_TRUE(fresh.has_value());
    EXPECT_EQ(*fresh, 10);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    EXPECT_FALSE(cache.get(1).has_value());
}

TEST(LRUCacheTest, NoTtlMeansNoExpiry) {
    LRUCache cache(3);
    cache.put(1, 10);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    auto result = cache.get(1);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, 10);
}