#include <benchmark/benchmark.h>
#include <vector>
#include <random>
#include <functional>

#include "../baseline/baseline.h"
#include "../tests/data_generators.hpp"
#include "bench_utils.hpp"

using namespace bench;

template <typename T, typename BinaryOp>
static void BaselineBinaryOp(benchmark::State& state, BinaryOp op) {
    const auto N = state.range(0);
    auto [a, b] = make_test_data<T>(seed, N);
    std::vector<T> result(N);

    for (auto _ : state) {
        baseline_binary_op(a, b, result, op);
        benchmark::DoNotOptimize(result.data());
        benchmark::ClobberMemory();
    }
}

// Сложение
template <typename T>
static void BaselineAdd(benchmark::State& state) {
    BaselineBinaryOp<T>(state, std::plus<T>{});
}

// Деление
template <typename T>
static void BaselineDiv(benchmark::State& state) {
    BaselineBinaryOp<T>(state, std::divides<T>{});
}

// Умножение
template <typename T>
static void BaselineMul(benchmark::State& state) {
    BaselineBinaryOp<T>(state, std::multiplies<T>{});
}

// Вычитание
template <typename T>
static void BaselineSub(benchmark::State& state) {
    BaselineBinaryOp<T>(state, std::minus<T>{});
}

// int32_t
BENCHMARK_TEMPLATE1(BaselineAdd, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineDiv, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineMul, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineSub, int32_t)->Apply(problems)->Unit(benchmark::kMicrosecond);

// float
BENCHMARK_TEMPLATE1(BaselineAdd, float)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineDiv, float)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineMul, float)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineSub, float)->Apply(problems)->Unit(benchmark::kMicrosecond);

// double
BENCHMARK_TEMPLATE1(BaselineAdd, double)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineDiv, double)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineMul, double)->Apply(problems)->Unit(benchmark::kMicrosecond);
BENCHMARK_TEMPLATE1(BaselineSub, double)->Apply(problems)->Unit(benchmark::kMicrosecond);

BENCHMARK_MAIN();