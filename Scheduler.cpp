#include "Scheduler.h"
#include <algorithm>
#include <iostream>
#include <iomanip>

namespace RTOS {

Scheduler::Scheduler() : running_(false), schedulerThread_(nullptr) {}

Scheduler::~Scheduler() {
    stop();
}

void Scheduler::addThread(std::unique_ptr<Thread> thread) {
    threads_.push_back(std::move(thread));
}

void Scheduler::start() {
    if (running_) {
        return;
    }

    running_ = true;

    // Sort threads by priority (highest first)
    std::sort(threads_.begin(), threads_.end(),
        [](const std::unique_ptr<Thread>& a, const std::unique_ptr<Thread>& b) {
            return static_cast<int>(a->getPriority()) > static_cast<int>(b->getPriority());
        });

    // Start all threads
    for (auto& thread : threads_) {
        thread->start();
    }

    // Start scheduler monitoring thread
    schedulerThread_ = std::make_unique<std::thread>(&Scheduler::schedulerLoop, this);
}

void Scheduler::stop() {
    if (!running_) {
        return;
    }

    running_ = false;

    if (schedulerThread_ && schedulerThread_->joinable()) {
        schedulerThread_->join();
    }

    // Join all threads
    for (auto& thread : threads_) {
        thread->join();
    }
}

void Scheduler::schedulerLoop() {
    while (running_) {
        // Monitor thread execution (could implement more sophisticated scheduling here)
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Scheduler::printStatus() const {
    std::cout << "\n=== RTOS Scheduler Status ===" << std::endl;
    std::cout << std::left << std::setw(20) << "Thread Name"
              << std::setw(12) << "Priority"
              << std::setw(12) << "State"
              << std::setw(15) << "Exec Count" << std::endl;
    std::cout << std::string(59, '-') << std::endl;

    for (const auto& thread : threads_) {
        std::string priorityStr;
        switch (thread->getPriority()) {
            case ThreadPriority::LOW: priorityStr = "LOW"; break;
            case ThreadPriority::NORMAL: priorityStr = "NORMAL"; break;
            case ThreadPriority::HIGH: priorityStr = "HIGH"; break;
            case ThreadPriority::CRITICAL: priorityStr = "CRITICAL"; break;
        }

        std::string stateStr;
        switch (thread->getState()) {
            case ThreadState::READY: stateStr = "READY"; break;
            case ThreadState::RUNNING: stateStr = "RUNNING"; break;
            case ThreadState::BLOCKED: stateStr = "BLOCKED"; break;
            case ThreadState::SUSPENDED: stateStr = "SUSPENDED"; break;
            case ThreadState::TERMINATED: stateStr = "TERMINATED"; break;
        }

        std::cout << std::left << std::setw(20) << thread->getName()
                  << std::setw(12) << priorityStr
                  << std::setw(12) << stateStr
                  << std::setw(15) << thread->getExecutionCount() << std::endl;
    }
    std::cout << std::endl;
}

} // namespace RTOS
