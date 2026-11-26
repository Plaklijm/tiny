#pragma once
#include <cstddef>
#include <type_traits>

namespace tiny::math
{
    // C++20 concept, to make sure a vector can only be occupied by arithmetic types
    template <typename T>
    concept arithmetic = std::is_arithmetic_v<T>;

    template <typename T>
    concept floating_point = std::is_floating_point_v<T>;

    using length_t = std::size_t;

    // Enforce support for vec 2, 3, 4
    template <length_t L, arithmetic T>
        requires (L >= 2 && L <= 4)
    struct vec;

    // Enforce support for every type of matrices, ranging from 2x2 to 4x4
    template <length_t L, arithmetic T>
        requires (L >= 2 && L <= 4)
    struct mat;

    // Quaternion is always a fixed size
    template <arithmetic T>
    struct quat;
}
