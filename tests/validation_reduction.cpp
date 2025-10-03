#include "../benchmarks/bench_utils.hpp"
#include "../simd/simd_reduction-inl.h"
#include "../baseline/reduction.h"
#include "data_generators.hpp"
#include <vector>
#include <iostream>
#include <hwy/aligned_allocator.h>

using namespace bench;

static std::set<std::string> reported_types;

template <typename T>
static void ValidateReduction(benchmark::State& state) {
    const auto N = static_cast<size_t>(state.range(0));

    {
        auto [vec_a, vec_b] = make_test_data<T>(seed, N);
        
        T baseline_result = baseline_reduction(vec_a);

        auto a = hwy::AllocateAligned<T>(N);
        std::copy(vec_a.begin(), vec_a.end(), a.get());
        T simd_result = simd_math::HWY_NAMESPACE::simd_reduction(a.get(), N);
        
        std::string type_name = typeid(T).name();
        if (!almost_equal(baseline_result, simd_result) && reported_types.find(type_name) == reported_types.end()) {
            std::cerr << std::fixed << "Mismatch" << ": baseline=" << baseline_result
                        << ", simd=" << simd_result << " Type simd: " << typeid(simd_result).name()
                        << " Type base: " << typeid(baseline_result).name()  << std::endl;
            reported_types.insert(type_name);
        }
    }

    for (auto _ : state) {
        (void)_;
    }
}

#define REGISTER_VALIDATE_REDUCTION(TYPE) \
    static void ValidateReduction_##TYPE(benchmark::State& s) { \
        ValidateReduction<TYPE>(s); \
    } \
    BENCHMARK(ValidateReduction_##TYPE)->Apply(validate_problem);

REGISTER_VALIDATE_REDUCTION(float)
REGISTER_VALIDATE_REDUCTION(double)
REGISTER_VALIDATE_REDUCTION(int32_t)

BENCHMARK_MAIN();