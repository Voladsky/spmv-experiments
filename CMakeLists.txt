cmake_minimum_required(VERSION 3.30.6)
project(SpMVExperiments)

set(CMAKE_CUDA_STANDARD 20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 99)

file(GLOB_RECURSE SOURCE_FILES "src/*.cc" "src/*.c")

add_executable(spmv ${SOURCE_FILES})
target_include_directories(spmv PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(spmv-lib "src/containers.cc")
target_include_directories(spmv-lib PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

set_target_properties(spmv PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

FetchContent_Declare(
  googlebenchmark
  URL https://github.com/google/benchmark/archive/refs/tags/v1.8.0.zip
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest googlebenchmark)

enable_testing()

file(GLOB_RECURSE TEST_SOURCES "tests/*.cc")
add_executable(tests ${TEST_SOURCES})
target_link_libraries(tests PRIVATE
        GTest::gtest_main
        spmv-lib
)
target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
include(GoogleTest)
gtest_discover_tests(tests)

file(GLOB_RECURSE BENCH_SOURCES "benchmark/*.cc")
add_executable(benchmarks ${BENCH_SOURCES})
target_link_libraries(benchmarks PRIVATE
        spmv-lib
        benchmark::benchmark
)
target_include_directories(benchmarks PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

