#pragma once

#include <thread>
#include <threadning/detail/deque.h>
#include <threadning/detail/task.h>

namespace threadning::detail {

struct Worker {
    size_t id;
    TaskDeque deque;
    std::thread thread;

    explicit Worker(size_t id, size_t deque_capacity) : id(id), deque(deque_capacity) {};
};

} // namespace threadning::detail
