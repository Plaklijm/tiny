#pragma once
#include <cstddef>
#include <type_traits>
#include <concepts>

namespace tiny::math
{
    // C++20 concept, to make sure template type can only be occupied by arithmetic types
    template <typename T>
    concept arithmetic = std::is_arithmetic_v<T>;

    // Some operations require a floating point to work, enforce it through this
    template <typename T>
    concept floating_point = std::floating_point<T>;

    using length_t = std::size_t;

    // Enforce support for vec 2, 3, 4
    template <length_t L, arithmetic T>
        requires (L >= 2 && L <= 4)
    struct vec;

    // Enforce support for every type of square matrices, ranging from 2x2 to 4x4
    template <length_t L, arithmetic T>
        requires (L >= 2 && L <= 4)
    struct mat;

    // Quaternion is always a fixed size, under the hood it's a vec4 with fancy math
    template <floating_point T>
    struct quat;

    template <typename T>
    inline constexpr bool is_math_type_impl = false;
    template <length_t L, typename T>
    inline constexpr bool is_math_type_impl<mat<L, T>> = true;
    template <length_t L, typename T>
    inline constexpr bool is_math_type_impl<vec<L, T>> = true;
    template <typename T>
    inline constexpr bool is_math_type_impl<quat<T>> = true;

    // std::remove_cvref_t removes references and top level qualifiers (const, volatile), so const& are recognized
    template <typename T>
    inline constexpr bool is_math_type = is_math_type_impl<std::remove_cvref_t<T>>;

    template <typename T>
    concept math_type = is_math_type<T>;
}
