#pragma once
#include <benchmark/benchmark.h>

namespace bench {

constexpr size_t seed = 42;

inline void problems(benchmark::internal::Benchmark *b) {
  const std::vector<long> problem_size = {1024, 4096, 1024 * 1024,
                                          1024 * 1024 * 3};
  for (auto size : problem_size) {
    b->Args({size});
  }
}

inline void validate_problem(benchmark::internal::Benchmark *b) {
  const std::vector<long> problem_size = {1024 * 1024};
  for (auto size : problem_size) {
    b->Args({size});
  }
}

// Точное сравнение для целых
template <typename T>
inline typename std::enable_if<std::is_integral_v<T>, bool>::type
almost_equal(const T& a, const T& b) {
    return a == b;
}

// Приблизительное сравнение для float/double
template <typename T>
inline typename std::enable_if<std::is_floating_point_v<T>, bool>::type
almost_equal(const T& a, const T& b, T tolerance = std::is_same_v<T, float> ? 1e-5f : 1e-12) {
    return std::abs(a - b) <= tolerance;
}

} // namespace bench