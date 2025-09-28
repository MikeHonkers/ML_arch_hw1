#undef HWY_TARGET_INCLUDE
#define HWY_TARGET_INCLUDE "simd_bench.cpp"

#include <benchmark/benchmark.h>
#include <vector>
#include <random>
#include <functional>

#include <hwy/highway.h>
#include <hwy/aligned_allocator.h>
#include <hwy/per_target.h>

#include "../simd/simd-inl.h"
#include "../tests/data_generators.hpp"
#include "bench_utils.hpp"

using namespace bench;

template <typename T>
std::pair<hwy::AlignedFreeUniquePtr<T[]>, hwy::AlignedFreeUniquePtr<T[]>>
make_aligned_test_data(size_t seed, size_t N) {
    auto a = hwy::AllocateAligned<T>(N);
    auto b = hwy::AllocateAligned<T>(N);
    
    auto [vec_a, vec_b] = make_test_data<T>(seed, N);
    std::copy(vec_a.begin(), vec_a.end(), a.get());
    std::copy(vec_b.begin(), vec_b.end(), b.get());
    
    return {std::move(a), std::move(b)};
}

template <typename T, typename BinaryOp>
static void SIMDBinaryOp(benchmark::State& state, BinaryOp op) {
    const auto N = state.range(0);
    auto [a, b] = make_aligned_test_data<T>(seed, N);
    auto result = hwy::AllocateAligned<T>(N);

    for (auto _ : state) {
        simd_math::HWY_NAMESPACE::simd_binary_op(a.get(), b.get(), result.get(), N, op);
        benchmark::DoNotOptimize(result.get());
        benchmark::ClobberMemory();
    }
}

// Сложение
template <typename T>
static void SIMDAdd(benchmark::State& state) {
    SIMDBinaryOp<T>(state, std::plus<T>{});
}

// Деление
template <typename T>
static void SIMDDiv(benchmark::State& state) {
    SIMDBinaryOp<T>(state, std::divides<T>{});
}

// Умножение
template <typename T>
static void SIMDMul(benchmark::State& state) {
    SIMDBinaryOp<T>(state, std::multiplies<T>{});
}

// Вычитание
template <typename T>
static void SIMDSub(benchmark::State& state) {
    SIMDBinaryOp<T>(state, std::minus<T>{});
}

// int32_t
BENCHMARK_TEMPLATE1(SIMDAdd, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDDiv, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDMul, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDSub, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);

// float
BENCHMARK_TEMPLATE1(SIMDAdd, float)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDDiv, float)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDMul, float)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDSub, float)->Apply(problems)->Unit(benchmark::kMicrosecond);

// double
BENCHMARK_TEMPLATE1(SIMDAdd, double)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDDiv, double)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDMul, double)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(SIMDSub, double)->Apply(problems)->Unit(benchmark::kMicrosecond);

BENCHMARK_MAIN();