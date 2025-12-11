#include <gtest/gtest.h>
#include "rtos/Mutex.h"
#include <thread>
#include <vector>
#include <chrono>

class MutexTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(MutexTest, BasicLockUnlock) {
    RTOS::Mutex mutex;
    
    EXPECT_NO_THROW(mutex.lock());
    EXPECT_NO_THROW(mutex.unlock());
}

TEST_F(MutexTest, TryLock) {
    RTOS::Mutex mutex;
    
    EXPECT_TRUE(mutex.tryLock());
    mutex.unlock();
}

TEST_F(MutexTest, MutexGuard) {
    RTOS::Mutex mutex;
    int counter = 0;
    
    {
        RTOS::MutexGuard guard(mutex);
        counter++;
    } // Mutex should be unlocked here
    
    EXPECT_EQ(counter, 1);
    EXPECT_TRUE(mutex.tryLock());
    mutex.unlock();
}

TEST_F(MutexTest, ThreadSafety) {
    RTOS::Mutex mutex;
    int sharedCounter = 0;
    const int numThreads = 10;
    const int incrementsPerThread = 1000;
    
    std::vector<std::thread> threads;
    
    for (int i = 0; i < numThreads; ++i) {
        threads.emplace_back([&mutex, &sharedCounter, incrementsPerThread]() {
            for (int j = 0; j < incrementsPerThread; ++j) {
                RTOS::MutexGuard guard(mutex);
                sharedCounter++;
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    EXPECT_EQ(sharedCounter, numThreads * incrementsPerThread);
}

TEST_F(MutexTest, TryLockFor) {
    RTOS::Mutex mutex;
    
    mutex.lock();
    
    std::thread t([&mutex]() {
        bool locked = mutex.tryLockFor(std::chrono::milliseconds(50));
        EXPECT_FALSE(locked);
    });
    
    t.join();
    mutex.unlock();
}
