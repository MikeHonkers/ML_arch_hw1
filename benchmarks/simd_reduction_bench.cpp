#undef HWY_TARGET_INCLUDE
#define HWY_TARGET_INCLUDE "simd_reduction_bench.cpp"

#include <benchmark/benchmark.h>
#include <vector>
#include <random>
#include <functional>

#include <hwy/highway.h>
#include <hwy/aligned_allocator.h>
#include <hwy/per_target.h>

#include "../simd/simd_reduction-inl.h"
#include "../tests/data_generators.hpp"
#include "bench_utils.hpp"

using namespace bench;

template <typename T>
hwy::AlignedFreeUniquePtr<T[]>
make_aligned_test_data(size_t seed, size_t N) {
    auto ptr = hwy::AllocateAligned<T>(N);
    auto [vec_a, vec_b] = make_test_data<T>(seed, N);
    std::copy(vec_a.begin(), vec_a.end(), ptr.get());
    return ptr;
}

template <typename T>
static void SIMDReduction(benchmark::State& state) {
    const auto N = state.range(0);
    auto a = make_aligned_test_data<T>(seed, N);

    T result;
    for (auto _ : state) {
        result = simd_math::HWY_NAMESPACE::simd_reduction(a.get(), N);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
}

// int32_t
BENCHMARK_TEMPLATE1(SIMDReduction, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);

// float
BENCHMARK_TEMPLATE1(SIMDReduction, float)->Apply(problems)->Unit(benchmark::kMicrosecond);

// double
BENCHMARK_TEMPLATE1(SIMDReduction, double)->Apply(problems)->Unit(benchmark::kMicrosecond);

BENCHMARK_MAIN();