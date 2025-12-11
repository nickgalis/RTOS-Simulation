#include "Mutex.h"

namespace RTOS {

void Mutex::lock() {
    mutex_.lock();
}

bool Mutex::tryLock() {
    return mutex_.try_lock();
}

bool Mutex::tryLockFor(std::chrono::milliseconds timeout) {
    return mutex_.try_lock_for(timeout);
}

void Mutex::unlock() {
    mutex_.unlock();
}

} // namespace RTOS
