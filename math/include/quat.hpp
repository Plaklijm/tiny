#pragma once

#include "setup.hpp"
#include "vec.hpp"

namespace tiny::math
{
    template <floating_point T>
    struct quat<T>
    {
        T x{}, y{}, z{}, w{};

        constexpr quat() = default;
        constexpr quat(const quat<T>& v) = default;

        constexpr explicit quat(T s) : x(s), y(s), z(s), w(s)
        {
        }

        constexpr quat(T x, T y, T z, T w) : x(x), y(y), z(z), w(w)
        {
        }

        template <typename X, typename Y, typename Z, typename W>
        constexpr quat(X x, Y y, Z z, W w) : x(static_cast<T>(x)), y(static_cast<T>(y)),
                                             z(static_cast<T>(z)), w(static_cast<T>(w))
        {
        }

        constexpr T& operator [](const length_t i)
        {
            switch (i)
            {
            default:
            case 0: return x;
            case 1: return y;
            case 2: return z;
            case 3: return w;
            }
        }

        constexpr const T& operator [](const length_t i) const
        {
            switch (i)
            {
            default:
            case 0: return x;
            case 1: return y;
            case 2: return z;
            case 3: return w;
            }
        }

        constexpr bool operator ==(const quat<T>& v) const = default;
        constexpr auto operator <=>(const quat<T>& v) const = default;
    };
}
