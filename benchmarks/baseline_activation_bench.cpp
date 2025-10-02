#include <benchmark/benchmark.h>
#include <vector>
#include <random>
#include <functional>

#include "../baseline/activation.h"
#include "../tests/data_generators.hpp"
#include "bench_utils.hpp"

using namespace bench;

template <typename T>
static void BaselineReLU(benchmark::State& state) {
    const auto N = state.range(0);
    auto [a, b] = make_test_data<T>(seed, N);
    std::vector<T> result(N);

    for (auto _ : state) {
        baseline_relu(a, result);
        benchmark::DoNotOptimize(result.data());
        benchmark::ClobberMemory();
    }
}

template <typename T>
static void BaselineSigmoid(benchmark::State& state) {
    const auto N = state.range(0);
    auto [a, b] = make_test_data<T>(seed, N);
    std::vector<T> result(N);

    for (auto _ : state) {
        baseline_sigmoid(a, result);
        benchmark::DoNotOptimize(result.data());
        benchmark::ClobberMemory();
    }
}

// int32_t
BENCHMARK_TEMPLATE1(BaselineReLU, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);

// float
BENCHMARK_TEMPLATE1(BaselineReLU, float)->Apply(problems)->Unit(benchmark::kMicrosecond);

// double
BENCHMARK_TEMPLATE1(BaselineReLU, double)->Apply(problems)->Unit(benchmark::kMicrosecond);

// float
BENCHMARK_TEMPLATE1(BaselineSigmoid, float)->Apply(problems)->Unit(benchmark::kMicrosecond);

// Для int бесполезно, для double нужны другие коэффициенты при апроксимации

BENCHMARK_MAIN();