```cpp
#include "kebab_case_system_name.hpp"

namespace kebab_case_system_name {

ThreadPool::ThreadPool(size_t thread_count) : stop_(false) {
    // Initialize the thread pool
    for (size_t i = 0; i < thread_count; ++i) {
        threads_.emplace_back([this] {
            while (!stop_) {
                ThreadPoolTask task;
                {
                    std::unique_lock<std::mutex> lock(mutex_);
                    condition_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
                    if (stop_ && tasks_.empty()) {
                        return;
                    }
                    task = std::move(tasks_.front());
                    tasks_.pop();
                }
                task.task();
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    // Clean up resources
    stop_ = true;
    condition_.notify_all();
    for (auto& thread : threads_) {
        thread.join();
    }
}

void ThreadPool::addTask(std::function<void()> task) {
    // Add a task to the thread pool
    std::unique_lock<std::mutex> lock(mutex_);
    tasks_.emplace_back(std::move(task));
    condition_.notify_one();
}

} // namespace kebab_case_system_name