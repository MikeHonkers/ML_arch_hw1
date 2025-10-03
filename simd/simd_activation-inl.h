#if defined(SIMD_ACTIV_INL_H_) == defined(HWY_TARGET_TOGGLE)
#ifdef SIMD_ACTIV_INL_H_
#undef SIMD_ACTIV_INL_H_
#else
#define SIMD_ACTIV_INL_H_
#endif

#include "hwy/highway.h"
#include <cmath>

HWY_BEFORE_NAMESPACE();
namespace simd_math {
namespace HWY_NAMESPACE {
namespace hn = hwy::HWY_NAMESPACE;


template <class T>
HWY_MAYBE_UNUSED void simd_relu(const T* HWY_RESTRICT in,
                                T* HWY_RESTRICT out,
                                size_t size) {
    using D = hn::ScalableTag<T>;
    constexpr D d;
    const size_t N = size;
    const size_t vec_size = hn::Lanes(d);
    const size_t num_vec = N & ~(vec_size - 1);

    const auto zero = hn::Zero(d);
    for (size_t i = 0; i < num_vec; i += vec_size) {
        auto v = hn::Load(d, in + i);
        hn::Store(hn::Max(zero, v), d, out + i);
    }
    
    for (size_t i = num_vec; i < N; ++i) {
        out[i] = (in[i] > T{0}) ? in[i] : T{0};
    }
}

template <class D>
HWY_INLINE auto SigmoidApprox(D d, auto x) {
    const auto lo = hn::Set(d, -11.5f);
    const auto hi = hn::Set(d, 11.5f);
    x = hn::Clamp(x, lo, hi); // защита от переполнения
    const auto invtwelve = hn::Set(d, 1.0f / 12.0f);
    auto f = hn::Mul(x, invtwelve);
    auto f2 = hn::Mul(f, f);

    const auto c0 = hn::Set(d, 0.00949107017368078f);
    const auto c1 = hn::Set(d, 0.0654858946800232f);
    const auto c2 = hn::Set(d, 0.231547489762306f - 0.00949107017368078f);
    const auto c3 = hn::Set(d, 0.530778527259827f);
    const auto c4 = hn::Set(d, 0.855334937572479f);
    const auto c5 = hn::Set(d, 0.500000894069672f);

    const auto d0 = hn::Set(d, 0.130970627069473f);
    const auto d1 = hn::Set(d, 3.99615288415589e-07f);
    const auto d2 = hn::Set(d, 1.06155431270599f - 0.130970627069473f);
    const auto d3 = hn::Set(d, 1.35144250634767e-06f);
    const auto d4 = hn::Set(d, 1.0f);

    auto a1 = hn::MulAdd(f2, c0, c1);
    auto a2 = hn::MulAdd(f2, a1, c2);
    auto a3 = hn::Sub(hn::MulAdd(f2, a2, c3), a1);
    auto a4 = hn::Sub(hn::MulAdd(f2, a3, c4), a2);
    auto num = hn::Sub(hn::MulAdd(f, a4, c5), a3);

    auto b1 = hn::MulAdd(f2, d0, d1);
    auto b2 = hn::MulAdd(f2, b1, d2);
    auto b3 = hn::Sub(hn::MulAdd(f2, b2, d3), b1);
    auto den = hn::Sub(hn::MulAdd(f, b3, d4), b2);

    return hn::Div(num, den);
}

// Я попытался по другому аппроксимировать, но эта лучше всего.
template <class T>
HWY_MAYBE_UNUSED void simd_sigmoid(const T* HWY_RESTRICT in,
                                   T* HWY_RESTRICT out,
                                   size_t size) {
    static_assert(std::is_same_v<T, float>, "Sigmoid approx for float only");
    using D = hn::ScalableTag<T>;
    constexpr D d;
    const size_t N = size;
    const size_t vec_size = hn::Lanes(d);
    const size_t num_vec = N & ~(vec_size - 1);

    for (size_t i = 0; i < num_vec; i += vec_size) {
        auto v = hn::Load(d, in + i);
        auto sig = SigmoidApprox(d, v);
        hn::Store(sig, d, out + i);
    }
    
    for (size_t i = num_vec; i < N; ++i) {
        float x = std::clamp(in[i], -11.5f, 11.5f);
        out[i] = 1.0f / (1.0f + std::exp(-x));
    }
}

}  // namespace HWY_NAMESPACE
}  // namespace simd_math
HWY_AFTER_NAMESPACE();

#endif  // SIMD_ACTIV_INL_H_