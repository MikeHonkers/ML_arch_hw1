cmake_minimum_required(VERSION 3.28)
project(SIMD_ops VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

find_package(hwy REQUIRED)
find_package(TBB REQUIRED)
find_package(benchmark REQUIRED)

add_compile_options(
    -Wall -Wextra -march=native
    $<$<CONFIG:RELEASE>:-O3>
    $<$<CONFIG:DEBUG>:-O0>
    $<$<CONFIG:DEBUG>:-ggdb3>
)

add_executable(main main.cpp)
target_include_directories(main PRIVATE ${CMAKE_SOURCE_DIR})

add_executable(bench_baseline benchmarks/baseline_bench.cpp)
target_include_directories(bench_baseline PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (bench_baseline benchmark::benchmark benchmark::benchmark_main)

add_executable(bench_simd benchmarks/simd_bench.cpp)
target_include_directories(bench_simd PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (bench_simd benchmark::benchmark benchmark::benchmark_main hwy::hwy)

add_executable(bench_baseline_reduction benchmarks/baseline_reduction_bench.cpp)
target_include_directories(bench_baseline_reduction PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (bench_baseline_reduction benchmark::benchmark benchmark::benchmark_main)

add_executable(bench_simd_reduction benchmarks/simd_reduction_bench.cpp)
target_include_directories(bench_simd_reduction PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (bench_simd_reduction benchmark::benchmark benchmark::benchmark_main hwy::hwy)

add_executable(bench_baseline_activation benchmarks/baseline_activation_bench.cpp)
target_include_directories(bench_baseline_activation PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (bench_baseline_activation benchmark::benchmark benchmark::benchmark_main)

add_executable(bench_simd_activation benchmarks/simd_activation_bench.cpp)
target_include_directories(bench_simd_activation PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (bench_simd_activation benchmark::benchmark benchmark::benchmark_main hwy::hwy)

add_executable(validate_binary_op tests/validation_binary_op.cpp)
target_include_directories(validate_binary_op PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (validate_binary_op benchmark::benchmark benchmark::benchmark_main hwy::hwy)

add_executable(validate_reduction tests/validation_reduction.cpp)
target_include_directories(validate_reduction PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (validate_reduction benchmark::benchmark benchmark::benchmark_main hwy::hwy)

add_executable(validate_activation tests/validation_activation.cpp)
target_include_directories(validate_activation PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries (validate_activation benchmark::benchmark benchmark::benchmark_main hwy::hwy)