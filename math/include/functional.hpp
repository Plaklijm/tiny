#pragma once
#include "setup.hpp"

namespace tiny::math
{
    template <length_t L, arithmetic T, typename F>
    constexpr auto map(const vec<L, T>& v, F f)
    {
        using R = std::invoke_result_t<F, T>;
        vec<L, R> result{};
        for (length_t i = 0; i < L; ++i)
            result[i] = f(v[i]);
        return result;
    }


    template <length_t L, arithmetic T, typename F>
    constexpr auto map(const vec<L, T>& a, const vec<L, T>& b, F f)
    {
        using R = std::invoke_result_t<F, T, T>;
        vec<L, R> result{};
        for (length_t i = 0; i < L; ++i)
            result[i] = f(a[i], b[i]);
        return result;
    }

    template <length_t L, arithmetic T, arithmetic U, typename F>
        requires std::same_as<T, U> // prevent silent conversions
    constexpr auto map(const vec<L, T>& a, U b, F f)
    {
        using R = std::invoke_result_t<F, T, T>;
        vec<L, R> result{};
        for (length_t i = 0; i < L; ++i)
            result[i] = f(a[i], b);
        return result;
    }
}
