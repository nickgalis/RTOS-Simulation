#ifndef RTOS_SEMAPHORE_H
#define RTOS_SEMAPHORE_H

#include <mutex>
#include <condition_variable>
#include <chrono>

namespace RTOS {

class Semaphore {
public:
    explicit Semaphore(int count = 0);
    ~Semaphore() = default;

    // Prevent copying
    Semaphore(const Semaphore&) = delete;
    Semaphore& operator=(const Semaphore&) = delete;

    void signal();
    void wait();
    bool tryWait();
    bool waitFor(std::chrono::milliseconds timeout);
    int getCount() const;

private:
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    int count_;
};

} // namespace RTOS

#endif // RTOS_SEMAPHORE_H
