#include "deque/ring_buffer.h"
#include "utils.h"
#include <latch>
#include <mutex>
#include <thread>
#include <threadning/detail/deque.h>
#include <threadning/detail/task.h>
#include <vector>

using threadning::detail::TaskAction, threadning::detail::Task;
using threadning::detail::TaskDeque;

TEST_CASE("Deque operations and resize", "[deque]") {
    for (int i = 0; i < 100; i++) {
        constexpr size_t capacity = 1000;
        constexpr size_t num_tasks = capacity + 1;
        TaskDeque deque(capacity);

        TaskAction foo_action = [] { int a = 5; };

        for (int i = 0; i < num_tasks; i++) {
            deque.push(std::make_unique<Task>(foo_action));
        }
        CHECK(deque.capacity() == capacity * 2);

        std::mutex mtx;
        std::vector<std::unique_ptr<Task>> claimed_tasks;

        std::latch latch(3);

        auto steal_tasks = [&](TaskDeque& deque) {
            latch.arrive_and_wait();
            while (auto task = deque.steal()) {
                std::lock_guard lock(mtx);
                claimed_tasks.push_back(std::move(task));
            }
        };

        std::thread t1(steal_tasks, std::ref(deque));
        std::thread t2(steal_tasks, std::ref(deque));

        latch.arrive_and_wait();
        while (auto task = deque.pop()) {
            std::lock_guard lock(mtx);
            claimed_tasks.push_back(std::move(task));
        }

        t1.join();
        t2.join();

        REQUIRE(claimed_tasks.size() == num_tasks);
        REQUIRE_FALSE(deque.pop());
    }
}

TEST_CASE("Deque old buffers are reclaimed", "[deque]") {
    constexpr size_t capacity = 5;
    constexpr size_t expected_resizes = 4;
    constexpr size_t num_tasks = capacity << expected_resizes;
    {
        TaskDeque deque(capacity);
        REQUIRE(threadning::detail::num_instances == 1);

        TaskAction foo_action = [] { int a = 5; };

        for (int i = 0; i < num_tasks; i++) {
            deque.push(std::make_unique<Task>(foo_action));
        }

        REQUIRE(threadning::detail::num_instances == expected_resizes + 1);
    }
    REQUIRE(threadning::detail::num_instances == 0);
}
