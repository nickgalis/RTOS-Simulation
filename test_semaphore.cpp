#include <gtest/gtest.h>
#include "rtos/Semaphore.h"
#include <thread>
#include <chrono>

class SemaphoreTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(SemaphoreTest, InitialCount) {
    RTOS::Semaphore sem(5);
    EXPECT_EQ(sem.getCount(), 5);
}

TEST_F(SemaphoreTest, SignalIncrementsCount) {
    RTOS::Semaphore sem(0);
    
    sem.signal();
    EXPECT_EQ(sem.getCount(), 1);
    
    sem.signal();
    EXPECT_EQ(sem.getCount(), 2);
}

TEST_F(SemaphoreTest, WaitDecrementsCount) {
    RTOS::Semaphore sem(2);
    
    sem.wait();
    EXPECT_EQ(sem.getCount(), 1);
    
    sem.wait();
    EXPECT_EQ(sem.getCount(), 0);
}

TEST_F(SemaphoreTest, TryWait) {
    RTOS::Semaphore sem(1);
    
    EXPECT_TRUE(sem.tryWait());
    EXPECT_FALSE(sem.tryWait()); // Should fail, count is 0
}

TEST_F(SemaphoreTest, WaitBlocking) {
    RTOS::Semaphore sem(0);
    bool threadCompleted = false;
    
    std::thread t([&sem, &threadCompleted]() {
        sem.wait();
        threadCompleted = true;
    });
    
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    EXPECT_FALSE(threadCompleted);
    
    sem.signal();
    t.join();
    EXPECT_TRUE(threadCompleted);
}

TEST_F(SemaphoreTest, WaitForTimeout) {
    RTOS::Semaphore sem(0);
    
    auto start = std::chrono::high_resolution_clock::now();
    bool result = sem.waitFor(std::chrono::milliseconds(50));
    auto end = std::chrono::high_resolution_clock::now();
    
    EXPECT_FALSE(result);
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    EXPECT_GE(duration.count(), 40); // At least 40ms (allowing some tolerance)
}

TEST_F(SemaphoreTest, ProducerConsumer) {
    RTOS::Semaphore sem(0);
    std::atomic<int> consumed(0);
    const int itemsToProduce = 10;
    
    std::thread consumer([&sem, &consumed, itemsToProduce]() {
        for (int i = 0; i < itemsToProduce; ++i) {
            sem.wait();
            consumed++;
        }
    });
    
    std::thread producer([&sem, itemsToProduce]() {
        for (int i = 0; i < itemsToProduce; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            sem.signal();
        }
    });
    
    producer.join();
    consumer.join();
    
    EXPECT_EQ(consumed.load(), itemsToProduce);
}
