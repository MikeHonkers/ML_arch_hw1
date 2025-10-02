#if defined(SIMD_REDUC_INL_H_) == defined(HWY_TARGET_TOGGLE)
#ifdef SIMD_REDUC_INL_H_
#undef SIMD_REDUC_INL_H_
#else
#define SIMD_REDUC_INL_H_
#endif

#include "hwy/highway.h"

HWY_BEFORE_NAMESPACE();
namespace simd_math {
namespace HWY_NAMESPACE {
namespace hn = hwy::HWY_NAMESPACE;

template <class T>
HWY_MAYBE_UNUSED T simd_reduction(const T* HWY_RESTRICT a, size_t size) {
    using D = hn::ScalableTag<T>;
    constexpr D d;

    if (size == 0) {
        return T{0};
    }

    const size_t vec_size = hn::Lanes(d);
    const size_t num_vec = size & ~(vec_size - 1);

    auto sum_vec = hn::Zero(d);
    for (size_t i = 0; i < num_vec; i += vec_size) {
        sum_vec = hn::Add(sum_vec, hn::Load(d, a + i));
    }

    T sum = hn::ReduceSum(d, sum_vec);

    for (size_t i = num_vec; i < size; ++i) {
        sum += a[i];
    }

    return sum;
}

}  // namespace HWY_NAMESPACE
}  // namespace simd_math
HWY_AFTER_NAMESPACE();

#endif  // SIMD_REDUC_INL_H_