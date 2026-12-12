#include <gtest/gtest.h>

#include <cstdio>
#include <stdexcept>

#include "circular_buffer.h"

TEST(CircularBufferTest, Empty)
{
    CircularBuffer<int> buffer(3);

    EXPECT_TRUE(buffer.empty());
    EXPECT_FALSE(buffer.full());
    EXPECT_EQ(buffer.size(), 0u);
    EXPECT_EQ(buffer.capacity(), 3u);
}

TEST(CircularBufferTest, PushPop)
{
    CircularBuffer<int> buffer(3);
    buffer.push_back(10);
    buffer.push_back(20);
    buffer.push_back(30);

    EXPECT_TRUE(buffer.full());
    EXPECT_EQ(buffer.front(), 10);
    EXPECT_EQ(buffer.back(), 30);
    EXPECT_EQ(buffer.pop_front(), 10);
    EXPECT_EQ(buffer.pop_front(), 20);
    EXPECT_EQ(buffer.pop_front(), 30);
    EXPECT_TRUE(buffer.empty());
}

TEST(CircularBufferTest, Wraparound)
{
    CircularBuffer<int> buffer(3);
    buffer.push_back(10);
    buffer.push_back(20);
    buffer.push_back(30);
    buffer.pop_front();
    buffer.push_back(40);

    EXPECT_EQ(buffer.at(0), 20);
    EXPECT_EQ(buffer.at(1), 30);
    EXPECT_EQ(buffer.at(2), 40);
}

TEST(CircularBufferTest, Errors)
{
    EXPECT_THROW(CircularBuffer<int>(0), std::invalid_argument);

    CircularBuffer<int> buffer(1);
    EXPECT_THROW(buffer.pop_front(), std::underflow_error);
    buffer.push_back(42);
    EXPECT_THROW(buffer.push_back(99), std::overflow_error);
    EXPECT_THROW(buffer.at(1), std::out_of_range);
}

TEST(CircularBufferTest, Clear)
{
    CircularBuffer<int> buffer(2);
    buffer.push_back(10);
    buffer.push_back(20);
    buffer.clear();

    EXPECT_TRUE(buffer.empty());
    EXPECT_EQ(buffer.capacity(), 2u);
    buffer.push_back(30);
    EXPECT_EQ(buffer.front(), 30);
}

TEST(CircularBufferFileTest, SaveLoad)
{
    const char* path = "test_buffer.txt";
    CircularBuffer<int> source(3);
    source.push_back(10);
    source.push_back(20);
    source.save(path);

    auto loaded = CircularBuffer<int>::load(path);
    std::remove(path);

    EXPECT_EQ(loaded.capacity(), 3u);
    ASSERT_EQ(loaded.size(), 2u);
    EXPECT_EQ(loaded.front(), 10);
    EXPECT_EQ(loaded.back(), 20);
}
