#ifndef RTOS_MUTEX_H
#define RTOS_MUTEX_H

#include <mutex>
#include <chrono>

namespace RTOS {

class Mutex {
public:
    Mutex() = default;
    ~Mutex() = default;

    // Prevent copying
    Mutex(const Mutex&) = delete;
    Mutex& operator=(const Mutex&) = delete;

    void lock();
    bool tryLock();
    bool tryLockFor(std::chrono::milliseconds timeout);
    void unlock();

private:
    std::timed_mutex mutex_;
};

// RAII lock guard
class MutexGuard {
public:
    explicit MutexGuard(Mutex& mutex) : mutex_(mutex) {
        mutex_.lock();
    }

    ~MutexGuard() {
        mutex_.unlock();
    }

    // Prevent copying
    MutexGuard(const MutexGuard&) = delete;
    MutexGuard& operator=(const MutexGuard&) = delete;

private:
    Mutex& mutex_;
};

} // namespace RTOS

#endif // RTOS_MUTEX_H
