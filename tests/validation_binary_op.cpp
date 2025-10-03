#include "../benchmarks/bench_utils.hpp"
#include "../simd/simd-inl.h"
#include "../baseline/baseline.h"
#include "data_generators.hpp"
#include <vector>
#include <iostream>
#include <hwy/aligned_allocator.h>

using namespace bench;

template <typename T, typename BinaryOp>
static void ValidateBinaryOp(benchmark::State& state, BinaryOp op) {
    const auto N = static_cast<size_t>(state.range(0));

    {
        auto [vec_a, vec_b] = make_test_data<T>(seed, N);

        std::vector<T> baseline_result(N);
        baseline_binary_op(vec_a, vec_b, baseline_result, op);

        auto a = hwy::AllocateAligned<T>(N);
        auto b = hwy::AllocateAligned<T>(N);
        auto simd_result = hwy::AllocateAligned<T>(N);
        std::copy(vec_a.begin(), vec_a.end(), a.get());
        std::copy(vec_b.begin(), vec_b.end(), b.get());
        simd_math::HWY_NAMESPACE::simd_binary_op(a.get(), b.get(), simd_result.get(), N, op);
        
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

// Макрос для регистрации
#define REGISTER_VALIDATE_OP(NAME, OP, TYPE) \
    static void Validate##NAME##_##TYPE(benchmark::State& s) { \
        ValidateBinaryOp<TYPE>(s, OP<TYPE>{}); \
    } \
    BENCHMARK(Validate##NAME##_##TYPE)->Apply(validate_problem);

REGISTER_VALIDATE_OP(Add, std::plus, float)
REGISTER_VALIDATE_OP(Add, std::plus, double)
REGISTER_VALIDATE_OP(Add, std::plus, int32_t)

REGISTER_VALIDATE_OP(Mul, std::multiplies, float)
REGISTER_VALIDATE_OP(Mul, std::multiplies, double)
REGISTER_VALIDATE_OP(Mul, std::multiplies, int32_t)

REGISTER_VALIDATE_OP(Div, std::divides, float)
REGISTER_VALIDATE_OP(Div, std::divides, double)
REGISTER_VALIDATE_OP(Div, std::divides, int32_t)

REGISTER_VALIDATE_OP(Sub, std::minus, float)
REGISTER_VALIDATE_OP(Sub, std::minus, double)
REGISTER_VALIDATE_OP(Sub, std::minus, int32_t)

BENCHMARK_MAIN();