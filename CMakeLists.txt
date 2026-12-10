cmake_minimum_required(VERSION 3.23)
project(threadning VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
endif()

# Project-wide flags
add_library(project_options INTERFACE)
target_compile_options(
  project_options
  INTERFACE
    -Wall
    -Wextra
    -Wpedantic
)
if(PROJECT_IS_TOP_LEVEL)
  target_compile_options(
    project_options
    INTERFACE
      $<$<CONFIG:Debug>:-fsanitize=thread>
      $<$<CONFIG:Debug>:-Wno-tsan>
  )
  target_link_options(
    project_options
    INTERFACE $<$<CONFIG:Debug>:-fsanitize=thread>
  )
endif()

# The core library
add_library(
  threadning
  src/deque/deque.cpp
  src/deque/ring_buffer.cpp
  src/scheduler.cpp
)
add_library(threadning::threadning ALIAS threadning)
target_include_directories(
  threadning
  PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
    # Internal implementation headers are put in src/.
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_features(threadning PUBLIC cxx_std_23)
target_link_libraries(threadning PRIVATE $<BUILD_INTERFACE:project_options>)
# Specify public headers into a FILE_SET
target_sources(
  threadning
  PUBLIC
    FILE_SET HEADERS
      BASE_DIRS include
      FILES
        include/threadning/threadning.h
        include/threadning/future.h
        include/threadning/detail/deque.h
        include/threadning/detail/scheduler.h
        include/threadning/detail/task.h
        include/threadning/detail/worker.h
)

install(
  TARGETS threadning
  EXPORT threadningTargets
  FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
  EXPORT threadningTargets
  FILE threadningTargets.cmake
  NAMESPACE threadning::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/threadning
)

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/threadningConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/threadningConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/threadning
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/threadningConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(
  FILES
    ${CMAKE_CURRENT_BINARY_DIR}/threadningConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/threadningConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/threadning
)

if(PROJECT_IS_TOP_LEVEL)
  add_subdirectory(tests)
  add_subdirectory(bench)
endif()
