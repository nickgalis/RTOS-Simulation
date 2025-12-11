#include <gtest/gtest.h>
#include "rtos/Thread.h"
#include <atomic>
#include <chrono>

class ThreadTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(ThreadTest, ThreadCreation) {
    std::atomic<int> counter(0);
    
    auto func = [&counter]() {
        counter++;
    };
    
    RTOS::Thread thread("TestThread", func, RTOS::ThreadPriority::NORMAL);
    
    EXPECT_EQ(thread.getName(), "TestThread");
    EXPECT_EQ(thread.getPriority(), RTOS::ThreadPriority::NORMAL);
    EXPECT_EQ(thread.getState(), RTOS::ThreadState::READY);
}

TEST_F(ThreadTest, ThreadExecution) {
    std::atomic<int> counter(0);
    
    auto func = [&counter]() {
        counter++;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    };
    
    RTOS::Thread thread("TestThread", func, RTOS::ThreadPriority::NORMAL);
    thread.start();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    EXPECT_GT(counter.load(), 0);
    EXPECT_GT(thread.getExecutionCount(), 0);
}

TEST_F(ThreadTest, ThreadSuspendResume) {
    std::atomic<int> counter(0);
    
    auto func = [&counter]() {
        counter++;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    };
    
    RTOS::Thread thread("TestThread", func, RTOS::ThreadPriority::NORMAL);
    thread.start();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    int count1 = counter.load();
    
    thread.suspend();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    int count2 = counter.load();
    
    // Counter should not increase much while suspended
    EXPECT_LE(count2 - count1, 2);
    
    thread.resume();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    int count3 = counter.load();
    
    // Counter should increase after resume
    EXPECT_GT(count3, count2);
}

TEST_F(ThreadTest, ThreadPriorities) {
    RTOS::Thread lowPrio("Low", [](){}, RTOS::ThreadPriority::LOW);
    RTOS::Thread normalPrio("Normal", [](){}, RTOS::ThreadPriority::NORMAL);
    RTOS::Thread highPrio("High", [](){}, RTOS::ThreadPriority::HIGH);
    
    EXPECT_EQ(lowPrio.getPriority(), RTOS::ThreadPriority::LOW);
    EXPECT_EQ(normalPrio.getPriority(), RTOS::ThreadPriority::NORMAL);
    EXPECT_EQ(highPrio.getPriority(), RTOS::ThreadPriority::HIGH);
}
