cmake_minimum_required(VERSION 3.25)
project(railway-multigraphs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Additional compiler warnings for all targets defined here (not prebuilt dependencies whose headers
# are included as system headers)
add_compile_options(
  -Wall
  -Wextra
  -Wpedantic
  -Wconversion
  -Wshadow-all
  -Wold-style-cast
  -Wimplicit-fallthrough
  -Wextra-semi
  -Wdocumentation
)

# Core library (shared between main executable and tests)
add_library(railway_multigraphs_lib
    src/unvisited_queue.cpp
    src/network.cpp
)

# Linking to railway_multigraphs_lib requires headers in src
target_include_directories(railway_multigraphs_lib PUBLIC src)

# Build the main executable
add_executable(railway-multigraphs src/main.cpp)
target_link_libraries(railway-multigraphs PRIVATE railway_multigraphs_lib)

# Build tests
find_package(GTest REQUIRED)
add_executable(railway-multigraphs-tests
    tests/network_test.cpp
    tests/stop_test.cpp
    tests/track_test.cpp
    tests/unvisited_queue_test.cpp
)
target_link_libraries(railway-multigraphs-tests PRIVATE railway_multigraphs_lib GTest::gtest_main)

# Integrate with CTest
include(CTest)
include(GoogleTest)
gtest_discover_tests(railway-multigraphs-tests EXTRA_ARGS --gtest_color=yes)
