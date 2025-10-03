#include "../benchmarks/bench_utils.hpp"
#include "../simd/simd_activation-inl.h"
#include "../baseline/activation.h"
#include "data_generators.hpp"
#include <vector>
#include <iostream>
#include <hwy/aligned_allocator.h>

using namespace bench;

template <typename T>
static void ValidateReLU(benchmark::State& state) {
    const auto N = static_cast<size_t>(state.range(0));

    {
        auto [vec_a, vec_b] = make_test_data<T>(seed, N);
        std::vector<T> baseline_result(N);

        baseline_relu(vec_a, baseline_result);

        auto a = hwy::AllocateAligned<T>(N);
        std::copy(vec_a.begin(), vec_a.end(), a.get());
        auto simd_result = hwy::AllocateAligned<T>(N);
        simd_math::HWY_NAMESPACE::simd_relu(a.get(), simd_result.get(), N);
        
        for (size_t i = 0; i < N; ++i) {
            if (!almost_equal(baseline_result[i], simd_result[i])) {
                std::cerr << "Mismatch at index " << i
                          << ": baseline=" << baseline_result[i]
                          << ", simd=" << simd_result[i] << std::endl;
                std::abort();
            }
        }
    }

    for (auto _ : state) {
        (void)_;
    }
}

template <typename T>
static void ValidateSigmoid(benchmark::State& state) {
    const auto N = static_cast<size_t>(state.range(0));

    {
        auto [vec_a, vec_b] = make_test_data<T>(seed, N);
        std::vector<T> baseline_result(N);

        baseline_sigmoid(vec_a, baseline_result);

        auto a = hwy::AllocateAligned<T>(N);
        std::copy(vec_a.begin(), vec_a.end(), a.get());
        auto simd_result = hwy::AllocateAligned<T>(N);
        simd_math::HWY_NAMESPACE::simd_sigmoid(a.get(), simd_result.get(), N);
        
        for (size_t i = 0; i < N; ++i) {
            if (!almost_equal(baseline_result[i], simd_result[i])) {
                std::cerr << "Mismatch at index " << i
                          << ": baseline=" << baseline_result[i]
                          << ", simd=" << simd_result[i] << std::endl;
                std::abort();
            }
        }
    }

    for (auto _ : state) {
        (void)_;
    }
}

#define REGISTER_VALIDATE_RELU(TYPE) \
    static void ValidateReLU_##TYPE(benchmark::State& s) { \
        ValidateReLU<TYPE>(s); \
    } \
    BENCHMARK(ValidateReLU_##TYPE)->Apply(validate_problem);

#define REGISTER_VALIDATE_SIGMOID(TYPE) \
    static void ValidateSigmoid_##TYPE(benchmark::State& s) { \
        ValidateSigmoid<TYPE>(s); \
    } \
    BENCHMARK(ValidateSigmoid_##TYPE)->Apply(validate_problem);

REGISTER_VALIDATE_RELU(float)
REGISTER_VALIDATE_RELU(double)
REGISTER_VALIDATE_RELU(int32_t)

REGISTER_VALIDATE_SIGMOID(float)

BENCHMARK_MAIN();