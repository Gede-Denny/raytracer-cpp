#include "rt/render/thread_pool.hpp"

namespace rt {

ThreadPool::ThreadPool(size_t num_threads) {
  if (num_threads == 0) num_threads = 1;

  for (size_t i = 0; i < num_threads; ++i) {
    workers_.emplace_back([this]() {
      while (true) {
        std::function<void()> task;
        {
          std::unique_lock<std::mutex> lock(queue_mutex_);
          condition_.wait(lock, [this]() { return stop_ || !tasks_.empty(); });
          if (stop_ && tasks_.empty()) return;

          task = std::move(tasks_.front());
          tasks_.pop();
          ++active_tasks_;
        }

        task();

        {
          std::unique_lock<std::mutex> lock(queue_mutex_);
          --active_tasks_;
          if (tasks_.empty() && active_tasks_ == 0) {
            finished_cond_.notify_all();
          }
        }
      }
    });
  }
}

ThreadPool::~ThreadPool() {
  {
    std::unique_lock<std::mutex> lock(queue_mutex_);
    stop_ = true;
  }
  condition_.notify_all();
  for (std::thread& worker : workers_) {
    if (worker.joinable()) worker.join();
  }
}

void ThreadPool::enqueue(std::function<void()> task) {
  {
    std::unique_lock<std::mutex> lock(queue_mutex_);
    tasks_.push(std::move(task));
  }
  condition_.notify_one();
}

void ThreadPool::wait_all() {
  std::unique_lock<std::mutex> lock(queue_mutex_);
  finished_cond_.wait(
      lock, [this]() { return tasks_.empty() && active_tasks_ == 0; });
}

}  // namespace rt