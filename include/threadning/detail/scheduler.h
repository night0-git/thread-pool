#pragma once

#include <threadning/detail/deque.h>
#include <threadning/detail/task.h>
#include <threadning/detail/worker.h>
#include <vector>

namespace threadning::detail {

constexpr size_t DEQUE_CAPACITY = 1024;

class Scheduler {
  private:
    std::vector<std::unique_ptr<Worker>> workers;

    TaskDeque injector{DEQUE_CAPACITY};

    std::atomic<uint32_t> state{0};
    static constexpr uint32_t SHUTDOWN_BIT = 1u << 31;
    static constexpr uint32_t COUNT_MASK = ~SHUTDOWN_BIT;

    void worker_loop(size_t worker_id);

  public:
    explicit Scheduler(int num_workers);
    ~Scheduler();

    void enqueue(std::unique_ptr<Task> t);
};

} // namespace threadning::detail
