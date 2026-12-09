#pragma once
#include "common.hpp"
#include "math_operations.hpp"
#include "setup.hpp"
#include "types.hpp"
#include "vec.hpp"

namespace tiny::math
{
    // general shape that is an axis aligned bounding box, works in multiple dimensions
    template <length_t L, real T>
    struct aabb
    {
        vec<L, T> min;
        vec<L, T> max;
    };

    // generalized round ball object, works in multiple dimensions
    template <length_t L, real T>
    struct ball
    {
        vec<L, T> center;
        T radius;
    };

    using aabb2d = aabb<2, float>;
    using daabb2d = aabb<2, double>;

    // circle is the 2d definition of a ball
    using circle = ball<2, float>;
    using dcircle = ball<2, double>;

    // sphere is the 3d definition of a ball
    using sphere = ball<3, float>;
    using dsphere = ball<3, double>;

    template <length_t L, real T>
    constexpr aabb<L, T> create_aabb(vec<L, T> min, vec<L, T> max)
    {
        aabb<L, T> a;
        a.min = min;
        a.max = max;
        return a;
    }

    template <length_t L, real T>
    constexpr aabb<L, T> create_aabb_center(const vec<L, T>& center, const vec<L, T>& half_size)
    {
        aabb<L, T> a;
        a.min = center - half_size;
        a.max = center + half_size;
        return a;
    }

    template <length_t L, real T>
    constexpr vec<L, T> center(const aabb<L, T>& a)
    {
        return (a.min + a.max) * T{.5};
    }

    template <length_t L, real T>
    constexpr vec<L, T> center(const ball<L, T>& a)
    {
        return a.center;
    }

    template <length_t L, real T>
    constexpr aabb<L, T> translate(aabb<L, T> a, const vec<L, T>& offset)
    {
        a.min = a.min + offset;
        a.max = a.max + offset;

        return a;
    }

    template <length_t L, real T>
    constexpr ball<L, T> translate(ball<L, T> a, const vec<L, T>& offset)
    {
        a.center += offset;
        return a;
    }

    template <length_t L, real T>
    constexpr aabb<L, T> move_center(aabb<L, T> a, const vec<L, T>& new_pos)
    {
        const auto delta = new_pos - center(a);
        return translate(a, delta);
    }

    template <length_t L, real T>
    constexpr ball<L, T> move_center(ball<L, T> a, const vec<L, T>& new_pos)
    {
        const auto delta = new_pos - center(a);
        return translate(a, delta);
    }

    // Real-Time Collision Detection - Christer Ericson
    // 5.1.3.1 Distance of Point to AABB
    template <length_t L, real T>
    constexpr T sq_dist_point_aabb(const vec<L, T>& p, const aabb<L, T>& b)
    {
        T sq_dist{};

        for (length_t i = 0; i < L; ++i)
        {
            T v = p[i];
            // count any excess distance outside the box's extend
            if (v < b.min[i]) sq_dist += square((b.min[i] - v));
            if (v > b.max[i]) sq_dist += square((v - b.max[i]));
        }

        return sq_dist;
    }

    // Real-Time Collision Detection - Christer Ericson
    // 5.1.3 Closest Point on AABB to Point
    // given point p, return the point on or in the aabb that is closet to p
    template <length_t L, real T>
    constexpr vec<L, T> closest_point_on_aabb(vec<L, T> p, const aabb<L, T>& b)
    {
        vec<L, T> point{};
        for (length_t i = 0; i < L; ++i)
        {
            T v = p[i];
            // if the point is outside the box, clamp it to the box, otherwise keep it
            v = max(v, b.min[i]);
            v = min(v, b.max[i]);
            point[i] = v;
        }
    }

    // Real-Time Collision Detection - Christer Ericson
    // 4.2.1 AABB-AABB Intersection
    template <length_t L, real T>
    constexpr bool overlaps(const aabb<L, T>& a, const aabb<L, T>& b)
    {
        for (length_t i = 0; i < L; ++i)
        {
            // check for gap on axis, if there is atleast 1 axis with a gap, we can return. Means we get an early out
            if (a.max[i] < b.min[i] || a.min[i] > b.max[i])
                return false;
        }
        return true;
    }

    // Real-Time Collision Detection - Christer Ericson
    // 4.3.1 Sphere-sphere Intersection
    template <length_t L, real T>
    constexpr bool overlaps(const ball<L, T>& a, const ball<L, T>& b)
    {
        const auto dist2 = distance_squared(a.center, b.center);
        return dist2 <= square(a.radius + b.radius);
    }

    // Real-Time Collision Detection - Christer Ericson
    // 5.2.5 Testing Sphere Against AABB
    template <length_t L, real T>
    constexpr bool overlaps(const ball<L, T>& a, const aabb<L, T>& b)
    {
        const auto sq_dist = sq_dist_point_aabb(a.center, b);
        return sq_dist <= square(a.radius);
    }
}
