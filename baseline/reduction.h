#pragma once

#include <vector>
#include <stdexcept>

// Функция для реализации суммирования всех эллементов массива. 

template <class T>
__attribute__((optimize("no-tree-vectorize"))) static T
baseline_reduction(const std::vector<T>& a)
{
    T sum = T{}; // Инициализация нулём
    const size_t N = a.size();

    for (size_t i = 0; i < N; ++i) {
        sum += a[i];
    }

    return sum;
}