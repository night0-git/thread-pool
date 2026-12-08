cmake_minimum_required(VERSION 3.23)

include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(tests
  ut_future.cpp
  ut_deque.cpp
  it_thread_pool.cpp
  stress_tests.cpp
)
target_link_libraries(tests PRIVATE
  thread_pool
  Catch2::Catch2WithMain
)
target_include_directories(tests PRIVATE
  ${PROJECT_SOURCE_DIR}/src
)
