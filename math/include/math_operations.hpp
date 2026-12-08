#pragma once
#include <cfloat>
#include <cmath>
#include <limits>
#include "vec.hpp"
#include "mat.hpp"

namespace tiny::math
{
    template <floating_point T>
    bool nearly_equal(T a, T b, std::type_identity_t<T> epsilon)
    {
        return std::abs(a - b) <= epsilon;
    }

    template <length_t L, floating_point T>
    bool nearly_equal(const vec<L, T>& a, const vec<L, T>& b, std::type_identity_t<T> epsilon)
    {
        for (length_t i = 0; i < L; ++i)
        {
            if (!nearly_equal(a[i], b[i], epsilon))
                return false;
        }
        return true;
    }

    /**
     * @brief Calculate the dot product of two vectors
     * 
     * The dot product is calculated using:
     * \f[
     *     a \cdot b = \sum_{i=1}^{n} a_i b_i = \lVert a \rVert \lVert b \rVert \cos\theta
     * \f]
     * where \f$\theta\f$ is the angle between a and b. The sign tells you their relative direction:
     * - positive: they point the same way (\f$\theta < 90^\circ\f$)
     * - zero: they are perpendicular
     * - negative: they point opposite ways (\f$\theta > 90^\circ\f$)
     *
     * If both vectors are normalized, the result is exactly \f$\cos\theta\f$.
     * 
     * @param a The first vector
     * @param b The second vector
     * @return The dot product of a and b
     */
    template <length_t L, arithmetic T>
    constexpr T dot(const vec<L, T>& a, const vec<L, T>& b)
    {
        T result{};
        for (length_t i = 0; i < L; ++i)
        {
            result += a[i] * b[i];
        }
        return result;
    }

    /**
     * @brief Calculate the squared magnitude (length) of a vector
     * 
     * The magnitude is calculated using:
     * \f[
     *     ||v||^2 = v_1^2 + v_2^2 + \cdots + v_n^2
     * \f]
     * @param v The vector
     * @return The squared magnitude of the vector
     */
    template <length_t L, arithmetic T>
    constexpr T length_squared(const vec<L, T>& v)
    {
        return dot(v, v);
    }

    /**
     * @brief Calculate the magnitude (length) of a vector
     * 
     * The magnitude is calculated using:
     * \f[
     *     ||v|| = \sqrt{v_1^2 + v_2^2 + \cdots + v_n^2}
     * \f]
     * @param v The vector
     * @return The magnitude of the vector
     */
    template <length_t L, floating_point T>
    T length(const vec<L, T>& v)
    {
        return std::sqrt(length_squared(v));
    }

    /**
     * @brief By normalizing we compute a unit vector that points in the same direction as a non-zero vector 
     * 
     * To normalize we:
     * \f[
     *     \hat{v} = \frac{v}{||v||}, \quad
     *     ||v|| = \sqrt{v_1^2 + v_2^2 + \cdots + v_n^2}
     * \f]
     * @note this needs to be a non-zero, floating point vector. A zero vector cannot be normalized because:
     * 1. Mathematically it would cause a division by zero
     * 2. Geometrically it does not define a direction
     * @param v Vector to normalize
     * @return A unit vector with the same direction as v
     */
    template <length_t L, floating_point T>
    vec<L, T> normalize(const vec<L, T>& v) { return v / length(v); }

    /**
     * @brief By normalizing we compute a unit vector that points in the same direction as a non-zero vector
     * It guards against zero vectors by returning a default constructed vector
     * 
     * To normalize we:
     * \f[
     *     \hat{v} = \frac{v}{||v||}, \quad
     *     ||v|| = \sqrt{v_1^2 + v_2^2 + \cdots + v_n^2}
     * \f]
     * @note If the length of v is too close to zero to normalize reliably, a zero vector is returned instead.
     * @param v Vector to safely normalize
     * @return A unit vector with the same direction as v, or a zero vector if v has (near-)zero length
     */
    template <length_t L, floating_point T>
    vec<L, T> safe_normalize(const vec<L, T>& v)
    {
        const auto l = length(v);
        if (l > std::numeric_limits<T>::epsilon())
        {
            return v / l;
        }

        // fallback to if the vector is 0, it constructs a default vec
        return vec<L, T>{};
    }

    template <length_t L, floating_point T>
    constexpr bool is_normalized(const vec<L, T>& v)
    {
        return std::abs(length_squared(v) - T{1}) <= FLT_EPSILON;
    }

    /**
     * @brief Calculate the squared distance between two points
     * 
     * The distance is calculated using 
     * \f[
     *     d(a, b)^2 = ||b - a||^2 = (b_1 - a_1)^2 + (b_2 - a_2)^2 + \cdots + (b_n - a_n)^2
     * \f]
     * Conceptually, you can think of the distance between 2 points as the length squared of the vector pointing from A to B
     * 
     * @param a The first point
     * @param b The second point
     * @return The squared distance between a and b
     */
    template <length_t L, arithmetic T>
    constexpr T distance_squared(const vec<L, T>& a, const vec<L, T>& b)
    {
        return length_squared(b - a);
    }

    /**
     * @brief Calculate the distance between two points
     * 
     * The distance is calculated using 
     * \f[
     *     d(a, b) = ||b - a|| = \sqrt{(b_1 - a_1)^2 + (b_2 - a_2)^2 + \cdots + (b_n - a_n)^2}
     * \f]
     * Conceptually, you can think of the distance between 2 points as the length of the vector pointing from A to B
     * @param a The first point
     * @param b The second point
     * @return The distance between a and b
     */
    template <length_t L, floating_point T>
    T distance(const vec<L, T>& a, const vec<L, T>& b)
    {
        return length(b - a);
    }

    /**
     * @brief
     * @param a 
     * @param b 
     * @return 
     */
    template <length_t L, floating_point T>
        requires (L == 3)
    constexpr vec<L, T> cross(const vec<L, T>& a, const vec<L, T>& b)
    {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    /**
     * @brief
     * @param a 
     * @param b 
     * @return 
     */
    template <length_t L, floating_point T>
        requires (L == 4)
    constexpr vec<L, T> cross(const vec<L, T>& a, const vec<L, T>& b)
    {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x,
            T{}
        };
    }

    /**
     * @brief
     * @param a 
     * @param b 
     * @return 
     */
    template <length_t L, floating_point T>
        requires (L == 2)
    constexpr T cross_2d(const vec<L, T>& a, const vec<L, T>& b)
    {
        return a.x * b.y - a.y * b.x;
    }

    template <floating_point T>
    constexpr vec<2, T> perp(const vec<2, T>& v)
    {
        return {-v.y, v.x};
    }

    template <length_t L, floating_point T>
    constexpr vec<L, T> project(const vec<L, T>& v, const vec<L, T>& onto)
    {
        return onto * dot(v, onto) / length_squared(onto);
    }

    template <length_t L, floating_point T>
    constexpr T angle(const vec<L, T>& a, const vec<L, T>& b)
    {
        const T c = dot(a, b) / (length(a) * length(b));
        return std::acos(clamp(c, T{-1}, T{1}));
    }

    template <math_type T>
    constexpr T identity()
    {
        return T{1};
    }

    template <length_t L, floating_point T>
    constexpr mat<L, T> transpose(const mat<L, T>& m)
    {
        mat<L, T> result;
        for (length_t c = 0; c < L; ++c)
            for (length_t r = 0; r < L; ++r)
                result[r][c] = m[c][r];
        return result;
    }

    template <floating_point T>
    mat<2, T> rotation(const T angle)
    {
        return mat<2, T>{
            std::cos(angle), std::sin(angle),
            -std::sin(angle), std::cos(angle)
        };
    }

    template <floating_point T>
    mat<3, T> rotation_x(const T angle)
    {
        return mat<3, T>{
            1, 0, 0,
            0, std::cos(angle), std::sin(angle),
            0, -std::sin(angle), std::cos(angle)
        };
    }


    template <floating_point T>
    mat<3, T> rotation_y(const T angle)
    {
        return mat<3, T>{
            std::cos(angle), 0, -std::sin(angle),
            0, 1, 0,
            std::sin(angle), 0, std::cos(angle)
        };
    }


    template <floating_point T>
    mat<3, T> rotation_z(const T angle)
    {
        return mat<3, T>{
            std::cos(angle), std::sin(angle), 0,
            -std::sin(angle), std::cos(angle), 0,
            0, 0, 1
        };
    }

    template <floating_point T>
    mat<3, T> rotation(const vec<3, T>& axis, const T angle)
    {
        // precompute values
        const auto c = std::cos(angle);
        const auto s = std::sin(angle);
        const auto c1 = 1 - c;

        return mat<3, T>{
            axis.x * axis.x * c1 + c,
            axis.x * axis.y * c1 + axis.z * s,
            axis.x * axis.z * c1 - axis.y * s,
            axis.x * axis.y * c1 - axis.z * s,
            axis.y * axis.y * c1 + c,
            axis.y * axis.z * c1 + axis.x * s,
            axis.x * axis.z * c1 + axis.y * s,
            axis.y * axis.z * c1 - axis.x * s,
            axis.z * axis.z * c1 + c
        };
    }
}
