#include "Semaphore.h"

namespace RTOS {

Semaphore::Semaphore(int count) : count_(count) {}

void Semaphore::signal() {
    std::lock_guard<std::mutex> lock(mutex_);
    ++count_;
    cv_.notify_one();
}

void Semaphore::wait() {
    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait(lock, [this] { return count_ > 0; });
    --count_;
}

bool Semaphore::tryWait() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (count_ > 0) {
        --count_;
        return true;
    }
    return false;
}

bool Semaphore::waitFor(std::chrono::milliseconds timeout) {
    std::unique_lock<std::mutex> lock(mutex_);
    if (cv_.wait_for(lock, timeout, [this] { return count_ > 0; })) {
        --count_;
        return true;
    }
    return false;
}

int Semaphore::getCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return count_;
}

} // namespace RTOS
