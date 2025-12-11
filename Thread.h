#ifndef RTOS_THREAD_H
#define RTOS_THREAD_H

#include <functional>
#include <thread>
#include <atomic>
#include <string>

namespace RTOS {

enum class ThreadPriority {
    LOW = 0,
    NORMAL = 1,
    HIGH = 2,
    CRITICAL = 3
};

enum class ThreadState {
    READY,
    RUNNING,
    BLOCKED,
    SUSPENDED,
    TERMINATED
};

class Thread {
public:
    using ThreadFunction = std::function<void()>;

    Thread(const std::string& name, ThreadFunction func, ThreadPriority priority);
    ~Thread();

    // Prevent copying
    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;

    // Move operations
    Thread(Thread&&) noexcept;
    Thread& operator=(Thread&&) noexcept;

    void start();
    void suspend();
    void resume();
    void join();
    
    bool isRunning() const;
    ThreadPriority getPriority() const { return priority_; }
    ThreadState getState() const { return state_.load(); }
    const std::string& getName() const { return name_; }
    uint64_t getExecutionCount() const { return executionCount_.load(); }

private:
    void run();

    std::string name_;
    ThreadFunction function_;
    ThreadPriority priority_;
    std::atomic<ThreadState> state_;
    std::atomic<bool> shouldStop_;
    std::atomic<bool> suspended_;
    std::atomic<uint64_t> executionCount_;
    std::unique_ptr<std::thread> thread_;
};

} // namespace RTOS

#endif // RTOS_THREAD_H
