#include <benchmark/benchmark.h>
#include <vector>
#include <random>
#include <functional>

#include "../baseline/reduction.h"
#include "../tests/data_generators.hpp"
#include "bench_utils.hpp"

using namespace bench;

template <typename T>
static void BaselineReduction(benchmark::State& state) {
    const auto N = state.range(0);
    auto [a, b] = make_test_data<T>(seed, N);
    
    T result;
    for (auto _ : state) {
        result = baseline_reduction(a);
        benchmark::DoNotOptimize(result);
        benchmark::ClobberMemory();
    }
}

// int32_t
BENCHMARK_TEMPLATE1(BaselineReduction, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);

// float
BENCHMARK_TEMPLATE1(BaselineReduction, float)->Apply(problems)->Unit(benchmark::kMicrosecond);

// double
BENCHMARK_TEMPLATE1(BaselineReduction, double)->Apply(problems)->Unit(benchmark::kMicrosecond);

BENCHMARK_MAIN();