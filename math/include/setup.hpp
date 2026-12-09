#pragma once
#include <cstddef>
#include <type_traits>
#include <concepts>

namespace tiny::math
{
    template <typename T, typename... Us>
    concept one_of = (std::same_as<std::remove_cv_t<T>, Us> || ...);

    // Have an integer type, excludes bool and character types
    template <typename T>
    concept integer = std::integral<T> && !one_of<T, bool, char, wchar_t, char8_t, char16_t, char32_t>;

    // the std one checks for floating points
    template <typename T>
    concept real = std::floating_point<T>;

    // define a scalar, this is anything of a math type on which operations can happen
    template <typename T>
    concept scalar = (real<T> || integer<T>) && std::same_as<T, std::remove_cv_t<T>>;

    using length_t = std::size_t;

    // Enforce support for vec 2, 3, 4
    template <length_t L, scalar T>
        requires (L >= 2 && L <= 4)
    struct vec;

    // Enforce support for every type of square matrices, ranging from 2x2 to 4x4
    template <length_t L, real T>
        requires (L >= 2 && L <= 4)
    struct mat;

    // Quaternion is always a fixed size, under the hood it's a vec4 with fancy math
    template <real T>
    struct quat;

    template <typename T>
    inline constexpr bool is_math_type_impl = false;
    template <length_t L, real T>
    inline constexpr bool is_math_type_impl<mat<L, T>> = true;
    template <length_t L, scalar T>
    inline constexpr bool is_math_type_impl<vec<L, T>> = true;
    template <real T>
    inline constexpr bool is_math_type_impl<quat<T>> = true;

    // std::remove_cvref_t removes references and top level qualifiers (const, volatile), so const& are recognized
    template <typename T>
    inline constexpr bool is_math_type = is_math_type_impl<std::remove_cvref_t<T>>;

    template <typename T>
    concept math_type = is_math_type<T>;
}
