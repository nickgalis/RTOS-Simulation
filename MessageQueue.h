#ifndef RTOS_MESSAGE_QUEUE_H
#define RTOS_MESSAGE_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <optional>

namespace RTOS {

template<typename T>
class MessageQueue {
public:
    explicit MessageQueue(size_t maxSize = 100) : maxSize_(maxSize) {}

    bool send(const T& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.size() >= maxSize_) {
            return false;
        }
        queue_.push(message);
        cv_.notify_one();
        return true;
    }

    bool send(T&& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.size() >= maxSize_) {
            return false;
        }
        queue_.push(std::move(message));
        cv_.notify_one();
        return true;
    }

    std::optional<T> receive() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty(); });
        
        T message = std::move(queue_.front());
        queue_.pop();
        return message;
    }

    std::optional<T> tryReceive() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.empty()) {
            return std::nullopt;
        }
        
        T message = std::move(queue_.front());
        queue_.pop();
        return message;
    }

    std::optional<T> receiveFor(std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mutex_);
        if (!cv_.wait_for(lock, timeout, [this] { return !queue_.empty(); })) {
            return std::nullopt;
        }
        
        T message = std::move(queue_.front());
        queue_.pop();
        return message;
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        std::queue<T> empty;
        std::swap(queue_, empty);
    }

private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    size_t maxSize_;
};

} // namespace RTOS

#endif // RTOS_MESSAGE_QUEUE_H
