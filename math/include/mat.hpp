#pragma once
#include <compare>
#include "setup.hpp"
#include "vec.hpp"

// Definition of a Column major square matrix
namespace tiny::math
{
    template <arithmetic T>
    struct mat<2, T>
    {
    private:
        using type = vec<2, T>;
        type m_col[2];

    public:
        constexpr mat() = default;
        constexpr mat(const mat& v) = default;

        constexpr explicit mat(T s) :
            m_col{
                type(s, T(0)),
                type(T(0), s)
            }
        {
        }

        constexpr mat(T x1, T y1,
                      T x2, T y2) :
            m_col{
                type(x1, y1),
                type(x2, y2)
            }
        {
        }

        constexpr mat(type t0,
                      type t1) :
            m_col{
                t0,
                t1
            }
        {
        }

        template <arithmetic X0, arithmetic Y0,
            arithmetic X1, arithmetic Y1>
        constexpr mat(X0 x0, Y0 y0,
                      X1 x1, Y1 y1) :
            m_col{
                type(static_cast<T>(x0), static_cast<T>(y0)),
                type(static_cast<T>(x1), static_cast<T>(y1))
            }
        {
        }

        constexpr type& operator[](const length_t i) { return m_col[i]; }
        constexpr const type& operator[](const length_t i) const { return m_col[i]; }

        constexpr bool operator==(const mat&) const = default;
        constexpr auto operator<=>(const mat&) const = default;
    };

    template <arithmetic T>
    struct mat<3, T>
    {
    private:
        using type = vec<3, T>;
        type m_col[3];

    public:
        constexpr mat() = default;
        constexpr mat(const mat& v) = default;

        constexpr explicit mat(T s) :
            m_col{
                type(s, T(0), T(0)),
                type(T(0), s, T(0)),
                type(T(0), T(0), s)
            }
        {
        }

        constexpr mat(T x0, T y0, T z0,
                      T x1, T y1, T z1,
                      T x2, T y2, T z2) :
            m_col{
                type(x0, y0, z0),
                type(x1, y1, z1),
                type(x2, y2, z2)
            }
        {
        }

        constexpr mat(type t0,
                      type t1,
                      type t2) :
            m_col{
                t0,
                t1,
                t2
            }
        {
        }

        template <arithmetic X0, arithmetic Y0, arithmetic Z0,
            arithmetic X1, arithmetic Y1, arithmetic Z1,
            arithmetic X2, arithmetic Y2, arithmetic Z2>
        constexpr mat(X0 x0, Y0 y0, Z0 z0,
                      X1 x1, Y1 y1, Z1 z1,
                      X2 x2, Y2 y2, Z2 z2) :
            m_col{
                type(static_cast<T>(x0), static_cast<T>(y0), static_cast<T>(z0)),
                type(static_cast<T>(x1), static_cast<T>(y1), static_cast<T>(z1)),
                type(static_cast<T>(x2), static_cast<T>(y2), static_cast<T>(z2))
            }
        {
        }

        constexpr type& operator[](const length_t i) { return m_col[i]; }
        constexpr const type& operator[](const length_t i) const { return m_col[i]; }

        constexpr bool operator==(const mat&) const = default;
        constexpr auto operator<=>(const mat&) const = default;
    };

    template <arithmetic T>
    struct mat<4, T>
    {
    private:
        using type = vec<4, T>;
        type m_col[4];

    public:
        constexpr mat() = default;
        constexpr mat(const mat& v) = default;

        constexpr explicit mat(T s) :
            m_col{
                type(s, T(0), T(0), T(0)),
                type(T(0), s, T(0), T(0)),
                type(T(0), T(0), s, T(0)),
                type(T(0), T(0), T(0), s)
            }
        {
        }

        constexpr mat(T x0, T y0, T z0, T w0,
                      T x1, T y1, T z1, T w1,
                      T x2, T y2, T z2, T w2,
                      T x3, T y3, T z3, T w3) :
            m_col{
                type(x0, y0, z0, w0),
                type(x1, y1, z1, w1),
                type(x2, y2, z2, w2),
                type(x3, y3, z3, w3)
            }
        {
        }

        constexpr mat(type t0,
                      type t1,
                      type t2,
                      type t3) :
            m_col{
                t0,
                t1,
                t2,
                t3
            }
        {
        }

        template <arithmetic X0, arithmetic Y0, arithmetic Z0, arithmetic W0,
            arithmetic X1, arithmetic Y1, arithmetic Z1, arithmetic W1,
            arithmetic X2, arithmetic Y2, arithmetic Z2, arithmetic W2,
            arithmetic X3, arithmetic Y3, arithmetic Z3, arithmetic W3>
        constexpr mat(X0 x0, Y0 y0, Z0 z0, W0 w0,
                      X1 x1, Y1 y1, Z1 z1, W1 w1,
                      X2 x2, Y2 y2, Z2 z2, W2 w2,
                      X3 x3, Y3 y3, Z3 z3, W3 w3) :
            m_col{
                type(static_cast<T>(x0), static_cast<T>(y0), static_cast<T>(z0), static_cast<T>(w0)),
                type(static_cast<T>(x1), static_cast<T>(y1), static_cast<T>(z1), static_cast<T>(w1)),
                type(static_cast<T>(x2), static_cast<T>(y2), static_cast<T>(z2), static_cast<T>(w2)),
                type(static_cast<T>(x3), static_cast<T>(y3), static_cast<T>(z3), static_cast<T>(w3))
            }
        {
        }

        constexpr type& operator[](const length_t i) { return m_col[i]; }
        constexpr const type& operator[](const length_t i) const { return m_col[i]; }

        constexpr bool operator==(const mat&) const = default;
        constexpr auto operator<=>(const mat&) const = default;
    };

    template <length_t L, arithmetic T>
    constexpr mat<L, T>& operator+=(mat<L, T>& a, const mat<L, T>& b)
    {
        for (length_t l = 0; l < L; ++l) a[l] += b[l];
        return a;
    }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator+(mat<L, T> a, const mat<L, T>& b) { return a += b; }

    template <length_t L, arithmetic T>
    constexpr mat<L, T>& operator-=(mat<L, T>& a, const mat<L, T>& b)
    {
        for (length_t l = 0; l < L; ++l) a[l] -= b[l];
        return a;
    }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator-(mat<L, T> a, const mat<L, T>& b) { return a -= b; }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator-(mat<L, T> m)
    {
        for (length_t l = 0; l < L; ++l) m[l] = -m[l];
        return m;
    } // negate matrix

    template <length_t L, arithmetic T>
    constexpr mat<L, T>& operator*=(mat<L, T>& m, const std::type_identity_t<T> s)
    {
        for (length_t l = 0; l < L; ++l) m[l] *= s;
        return m;
    }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator*(const mat<L, T>& a, const mat<L, T>& b)
    {
        mat<L, T> result;
        for (length_t i = 0; i < L; ++i)
        {
            vec<L, T> col{};
            for (length_t j = 0; j < L; ++j)
                col += a[j] * b[i][j];
            result[i] = col;
        }
        return result;
    }

    template <length_t L, arithmetic T>
    constexpr vec<L, T> operator*(const mat<L, T>& m, const vec<L, T>& v)
    {
        vec<L, T> result;
        for (length_t i = 0; i < L; ++i)
        {
            T val{};
            for (length_t j = 0; j < L; ++j)
                val += v[j] * m[j][i];
            result[i] = val;
        }
        return result;
    }

    template <length_t L, arithmetic T>
    constexpr mat<L, T>& operator*=(mat<L, T>& a, const mat<L, T>& b)
    {
        return a = a * b;
    }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator*(mat<L, T> m, const std::type_identity_t<T> s) { return m *= s; }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator*(const std::type_identity_t<T> s, mat<L, T> m) { return m *= s; }

    template <length_t L, floating_point T>
    constexpr mat<L, T>& operator/=(mat<L, T>& m, const std::type_identity_t<T> s)
    {
        T div = T(1) / s;
        for (length_t i = 0; i < L; ++i)
            m[i] *= div;
        return m;
    }

    template <length_t L, arithmetic T>
    constexpr mat<L, T> operator/(mat<L, T> m, const std::type_identity_t<T> s)
    {
        return m /= s;
    }
}
