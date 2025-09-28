#if defined(SIMD_BINARY_OP_INL_H_) == defined(HWY_TARGET_TOGGLE)
#ifdef SIMD_BINARY_OP_INL_H_
#undef SIMD_BINARY_OP_INL_H_
#else
#define SIMD_BINARY_OP_INL_H_
#endif

#include "hwy/highway.h"

HWY_BEFORE_NAMESPACE();
namespace simd_math {
namespace HWY_NAMESPACE {
namespace hn = hwy::HWY_NAMESPACE;

template <class T, class Op>
struct BinaryDispatcher;

// Сложение
template <class T>
struct BinaryDispatcher<T, std::plus<T>> {
  static HWY_INLINE auto Apply(auto d, auto a, auto b) {
    return hn::Add(a, b);
  }
};

// Вычитание
template <class T>
struct BinaryDispatcher<T, std::minus<T>> {
  static HWY_INLINE auto Apply(auto d, auto a, auto b) {
    return hn::Sub(a, b);
  }
};

// Умножение
template <class T>
struct BinaryDispatcher<T, std::multiplies<T>> {
  static HWY_INLINE auto Apply(auto d, auto a, auto b) {
    return hn::Mul(a, b);
  }
};

// Деление
template <class T>
struct BinaryDispatcher<T, std::divides<T>> {
  static HWY_INLINE auto Apply(auto d, auto a, auto b) {
    return hn::Div(a, b);
  }
};

template <class T, class BinaryOp>
HWY_MAYBE_UNUSED void simd_binary_op(const T* HWY_RESTRICT a,
                                const T* HWY_RESTRICT b,
                                T* HWY_RESTRICT out,
                                size_t size,
                                BinaryOp op) {
  using D = hn::ScalableTag<T>;
  constexpr D d;
  const size_t N = size;
  const size_t vec_size = hn::Lanes(d);
  const size_t num_vec = N & ~(vec_size - 1); // выравнивание

  // Векторная часть
  for (size_t i = 0; i < num_vec; i += vec_size) {
    const auto va = hn::Load(d, a + i);
    const auto vb = hn::Load(d, b + i);
    const auto vout = BinaryDispatcher<T, BinaryOp>::Apply(d, va, vb);
    hn::Store(vout, d, out + i);
  }

  // Хвост
  for (size_t i = num_vec; i < N; ++i) {
    out[i] = BinaryOp{}(a[i], b[i]);
  }
}

}  // namespace HWY_NAMESPACE
}  // namespace simd_binary_op
HWY_AFTER_NAMESPACE();

#endif  // SIMD_BINARY_OP_INL_H_
