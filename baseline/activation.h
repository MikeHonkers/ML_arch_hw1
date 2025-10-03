#pragma once

#include <vector>
#include <stdexcept>
#include <cmath>

// Функция для реализации ReLU. 

template <class T>
__attribute__((optimize("no-tree-vectorize"))) static void
baseline_relu(
    const std::vector<T>& a,
    std::vector<T>& out //std::vector результат
)
{
    const size_t N = a.size();

    if (out.size() != N) {
        out.resize(N);
    }

    for (size_t i = 0; i < N; ++i) {
        out[i] = (a[i] > T{0}) ? a[i] : T{0};
    }
}

// Функция для реализации Sigmoid. 

template <class T>
__attribute__((optimize("no-tree-vectorize"))) static void
baseline_sigmoid(
    const std::vector<T>& a,
    std::vector<T>& out //std::vector результат
)
{
    const size_t N = a.size();

    if (out.size() != N) {
        out.resize(N);
    }

    for (size_t i = 0; i < N; ++i) {
        out[i] = T{1} / (T{1} + std::exp(-a[i]));
    }
}