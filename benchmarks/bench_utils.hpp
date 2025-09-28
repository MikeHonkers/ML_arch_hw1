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
} // namespace bench