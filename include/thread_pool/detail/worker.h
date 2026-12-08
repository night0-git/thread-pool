#pragma once

#include <thread>
#include <thread_pool/detail/deque.h>
#include <thread_pool/detail/task.h>

namespace tp::detail {

struct Worker {
    size_t id;
    TaskDeque deque;
    std::thread thread;

    explicit Worker(size_t id, size_t deque_capacity) : id(id), deque(deque_capacity) {};
};

} // namespace tp::detail
