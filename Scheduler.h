#ifndef RTOS_SCHEDULER_H
#define RTOS_SCHEDULER_H

#include "Thread.h"
#include <vector>
#include <memory>
#include <atomic>

namespace RTOS {

class Scheduler {
public:
    Scheduler();
    ~Scheduler();

    // Prevent copying
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    void addThread(std::unique_ptr<Thread> thread);
    void start();
    void stop();
    void printStatus() const;

    size_t getThreadCount() const { return threads_.size(); }
    bool isRunning() const { return running_.load(); }

private:
    void schedulerLoop();
    
    std::vector<std::unique_ptr<Thread>> threads_;
    std::atomic<bool> running_;
    std::unique_ptr<std::thread> schedulerThread_;
};

} // namespace RTOS

#endif // RTOS_SCHEDULER_H
