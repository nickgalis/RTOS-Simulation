#include "Thread.h"
#include <chrono>
#include <iostream>

namespace RTOS {

Thread::Thread(const std::string& name, ThreadFunction func, ThreadPriority priority)
    : name_(name)
    , function_(std::move(func))
    , priority_(priority)
    , state_(ThreadState::READY)
    , shouldStop_(false)
    , suspended_(false)
    , executionCount_(0)
    , thread_(nullptr) {
}

Thread::~Thread() {
    shouldStop_ = true;
    suspended_ = false;
    if (thread_ && thread_->joinable()) {
        thread_->join();
    }
}

Thread::Thread(Thread&& other) noexcept
    : name_(std::move(other.name_))
    , function_(std::move(other.function_))
    , priority_(other.priority_)
    , state_(other.state_.load())
    , shouldStop_(other.shouldStop_.load())
    , suspended_(other.suspended_.load())
    , executionCount_(other.executionCount_.load())
    , thread_(std::move(other.thread_)) {
}

Thread& Thread::operator=(Thread&& other) noexcept {
    if (this != &other) {
        shouldStop_ = true;
        if (thread_ && thread_->joinable()) {
            thread_->join();
        }

        name_ = std::move(other.name_);
        function_ = std::move(other.function_);
        priority_ = other.priority_;
        state_ = other.state_.load();
        shouldStop_ = other.shouldStop_.load();
        suspended_ = other.suspended_.load();
        executionCount_ = other.executionCount_.load();
        thread_ = std::move(other.thread_);
    }
    return *this;
}

void Thread::start() {
    if (state_ != ThreadState::READY) {
        return;
    }
    
    state_ = ThreadState::RUNNING;
    thread_ = std::make_unique<std::thread>(&Thread::run, this);
}

void Thread::run() {
    while (!shouldStop_) {
        if (suspended_) {
            state_ = ThreadState::SUSPENDED;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }

        state_ = ThreadState::RUNNING;
        
        if (function_) {
            function_();
            executionCount_++;
        }

        // Small yield to allow other threads to run
        std::this_thread::sleep_for(std::chrono::microseconds(100));
    }

    state_ = ThreadState::TERMINATED;
}

void Thread::suspend() {
    suspended_ = true;
    state_ = ThreadState::SUSPENDED;
}

void Thread::resume() {
    suspended_ = false;
}

void Thread::join() {
    if (thread_ && thread_->joinable()) {
        thread_->join();
    }
}

bool Thread::isRunning() const {
    return state_ == ThreadState::RUNNING;
}

} // namespace RTOS
