#include <gtest/gtest.h>
#include "rtos/MessageQueue.h"
#include <thread>
#include <chrono>

class MessageQueueTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(MessageQueueTest, SendAndReceive) {
    RTOS::MessageQueue<int> queue;
    
    EXPECT_TRUE(queue.send(42));
    
    auto msg = queue.tryReceive();
    ASSERT_TRUE(msg.has_value());
    EXPECT_EQ(*msg, 42);
}

TEST_F(MessageQueueTest, FIFOOrder) {
    RTOS::MessageQueue<int> queue;
    
    queue.send(1);
    queue.send(2);
    queue.send(3);
    
    EXPECT_EQ(*queue.tryReceive(), 1);
    EXPECT_EQ(*queue.tryReceive(), 2);
    EXPECT_EQ(*queue.tryReceive(), 3);
}

TEST_F(MessageQueueTest, MaxSize) {
    RTOS::MessageQueue<int> queue(3);
    
    EXPECT_TRUE(queue.send(1));
    EXPECT_TRUE(queue.send(2));
    EXPECT_TRUE(queue.send(3));
    EXPECT_FALSE(queue.send(4)); // Should fail, queue is full
    
    EXPECT_EQ(queue.size(), 3);
}

TEST_F(MessageQueueTest, EmptyQueue) {
    RTOS::MessageQueue<int> queue;
    
    EXPECT_TRUE(queue.empty());
    queue.send(1);
    EXPECT_FALSE(queue.empty());
}

TEST_F(MessageQueueTest, TryReceiveEmpty) {
    RTOS::MessageQueue<int> queue;
    
    auto msg = queue.tryReceive();
    EXPECT_FALSE(msg.has_value());
}

TEST_F(MessageQueueTest, BlockingReceive) {
    RTOS::MessageQueue<int> queue;
    bool received = false;
    int value = 0;
    
    std::thread receiver([&queue, &received, &value]() {
        auto msg = queue.receive();
        value = *msg;
        received = true;
    });
    
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    EXPECT_FALSE(received);
    
    queue.send(99);
    receiver.join();
    
    EXPECT_TRUE(received);
    EXPECT_EQ(value, 99);
}

TEST_F(MessageQueueTest, ReceiveForTimeout) {
    RTOS::MessageQueue<int> queue;
    
    auto msg = queue.receiveFor(std::chrono::milliseconds(50));
    EXPECT_FALSE(msg.has_value());
}

TEST_F(MessageQueueTest, StructMessage) {
    struct TestMsg {
        int id;
        double value;
    };
    
    RTOS::MessageQueue<TestMsg> queue;
    
    TestMsg sent{42, 3.14};
    queue.send(sent);
    
    auto received = queue.tryReceive();
    ASSERT_TRUE(received.has_value());
    EXPECT_EQ(received->id, 42);
    EXPECT_DOUBLE_EQ(received->value, 3.14);
}

TEST_F(MessageQueueTest, Clear) {
    RTOS::MessageQueue<int> queue;
    
    queue.send(1);
    queue.send(2);
    queue.send(3);
    
    EXPECT_EQ(queue.size(), 3);
    queue.clear();
    EXPECT_EQ(queue.size(), 0);
    EXPECT_TRUE(queue.empty());
}
