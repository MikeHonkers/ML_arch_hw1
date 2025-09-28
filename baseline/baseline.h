#pragma once

#include <vector>
#include <stdexcept>

// Функция для реализации поэлементного наивного {+, -, *, /} над эллементами двух массивов. 

template <class T, class BinaryOp>
__attribute__((optimize("no-tree-vectorize"))) static void
baseline_binary_op(
    const std::vector<T>& a,
    const std::vector<T>& b,
    std::vector<T>& out, //std::vector результат
    BinaryOp op)
{
    const size_t N = a.size();

    if (b.size() != N) {
        throw std::invalid_argument("Input vectors must have the same size");
    }

    if (out.size() != N) {
        out.resize(N);
    }

    for (size_t i = 0; i < N; ++i) {
        out[i] = op(a[i], b[i]);
    }
}