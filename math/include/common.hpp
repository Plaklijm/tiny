#pragma once
#include "definitions.hpp"
#include "functional.hpp"
#include <cmath>

namespace tiny::math
{
    // Min
    template <arithmetic T>
    constexpr T min(T a, T b)
    {
        return a < b ? a : b;
    }

    template <length_t L, arithmetic T>
    constexpr vec<L, T> min(const vec<L, T>& a, const vec<L, T>& b)
    {
        return map(a, b, [](T a, T b) { return min(a, b); });
    }

    // Max
    template <arithmetic T>
    constexpr T max(T a, T b)
    {
        return a > b ? a : b;
    }

    template <length_t L, arithmetic T>
    constexpr vec<L, T> max(const vec<L, T>& a, const vec<L, T>& b)
    {
        return map(a, b, [](T a, T b) { return max(a, b); });
    }

    // Clamp
    template <arithmetic T>
    constexpr T clamp(T s, T min_val, T max_val)
    {
        return min(max_val, max(min_val, s));
    }

    template <length_t L, floating_point T>
    constexpr vec<L, T> clamp(const vec<L, T>& v, const vec<L, T>& min_val, const vec<L, T>& max_val)
    {
        return min(max_val, max(min_val, v));
    }

    template <length_t L, floating_point T>
    constexpr vec<L, bool> is_valid(const vec<L, T>& v)
    {
        return map(v, [](T s) { return !std::isnan(s) && !std::isinf(s); });
    }

    template <floating_point T>
    constexpr T to_radians(T deg)
    {
        return deg * deg_to_rad<T>;
    }

    template <floating_point T>
    constexpr T to_degrees(T rad)
    {
        return rad * rad_to_deg<T>;
    }

    template <arithmetic T>
    constexpr T square(T s)
    {
        return s * s;
    }

    template <floating_point T>
    constexpr T lerp(T a, T b, std::type_identity_t<T> t) // capture by type identity, it will be deduced from input
    {
        return (T{1} - t) * a + t * b;
    }

    template <length_t L, floating_point T>
    constexpr vec<L, T> lerp(vec<L, T> a, vec<L, T> b, std::type_identity_t<T> t)
    {
        return map(a, b, [t](T a, T b) { return lerp(a, b, t); });
    }

    template <length_t L, arithmetic T>
    constexpr vec<L, T> negate(const vec<L, T>& v)
    {
        return map(v, [](T s) { return -s; });
    }
}
