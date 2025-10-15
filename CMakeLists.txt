cmake_minimum_required(VERSION 3.30.6)
project(spmv_experiments)

set(CMAKE_CUDA_STANDARD 20)

file(GLOB_RECURSE SOURCE_FILES "src/*.cpp" "src/*.c")

add_executable(spmv_experiments ${SOURCE_FILES})

target_include_directories(spmv_experiments PRIVATE "./include")

set_target_properties(spmv_experiments PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON)
