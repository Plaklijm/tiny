#define GLM_ENABLE_EXPERIMENTAL
#include <catch2/catch_test_macros.hpp>
#include "tiny_math.hpp"
#include "utils.hpp"
#include "glm/vec2.hpp"
#include <glm/gtx/norm.hpp>

using namespace tiny;

constexpr float EPSILON = 0.0001f;
constexpr unsigned int ITERATIONS = 1000;

TEST_CASE("Vec2 Nearly equal")
{
    constexpr math::vector2d a{1.f, 2.f};

    REQUIRE(math::nearly_equal(a, math::vector2d{1.f, 2.00001f}, EPSILON));
    REQUIRE_FALSE(math::nearly_equal(a, math::vector2d{1.f, 3.f}, EPSILON));
    REQUIRE_FALSE(math::nearly_equal(a, math::vector2d{5.f, 2.f}, EPSILON));
}

//TEST_CASE("Absolute")
//{
//    constexpr math::vector2d a{-1.f, -2.f};
//    constexpr math::vector3d b{-1.f, -2.f, 3.f};
//    auto tempA = math::abs(a);
//    auto tempB = math::abs(b);
//
//    REQUIRE(tempA == math::vector2d{1.f, 2.f});
//
//    REQUIRE(tempB == math::vector3d{1.f, 2.f, 3.f});
//}

TEST_CASE("Vec2 Addition")
{
    constexpr math::vector2d a{1.f, 3.f};
    constexpr math::vector2d b{1.f, 5.3f};
    constexpr math::vector2d outcome{2.f, 8.3f};

    SECTION("operator+")
    {
        constexpr auto result = a + b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
    SECTION("operator+=")
    {
        auto result = a;

        result += b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
}

TEST_CASE("Vec2 Subtraction")
{
    constexpr math::vector2d a{1.f, 2.f};
    constexpr math::vector2d b{1.f, 5.3f};
    constexpr math::vector2d outcome{0.f, -3.3f};

    SECTION("operator-")
    {
        constexpr auto result = a - b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
    SECTION("operator-=")
    {
        auto result = a;

        result -= b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
}

TEST_CASE("Vec2 Multiplication")
{
    constexpr math::vector2d a{1.f, 2.f};
    constexpr float b{5.3f};
    constexpr math::vector2d outcome{5.3f, 10.6f};

    SECTION("operator*")
    {
        SECTION("vec * scalar")
        {
            constexpr auto result = a * b;

            CAPTURE(result);
            REQUIRE(math::nearly_equal(result, outcome, EPSILON));
        }

        SECTION("scalar * vec")
        {
            constexpr auto result = b * a;

            CAPTURE(result);
            REQUIRE(math::nearly_equal(result, outcome, EPSILON));
        }
    }
    SECTION("operator*=")
    {
        auto result = a;

        result *= b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
}

TEST_CASE("Vec2 Division")
{
    constexpr math::vector2d a{1.f, 2.f};
    constexpr float b{4.f};
    constexpr math::vector2d outcome{.25f, .5f};

    SECTION("operator/")
    {
        constexpr auto result = a / b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
    SECTION("operator/=")
    {
        auto result = a;

        result /= b;

        CAPTURE(result);
        REQUIRE(math::nearly_equal(result, outcome, EPSILON));
    }
}

TEST_CASE("Vec2 Negation")
{
    SECTION("Negate")
    {
        constexpr math::vector2d a{-1.f, 2.f};
        constexpr math::vector2d b{1.f, -2.f};

        REQUIRE(-a == b);
    }
}

TEST_CASE("Vec2 length")
{
    constexpr math::vector2d a{3.f, 4.f};
    constexpr float length = 5.f;
    constexpr float length2 = length * length;

    SECTION("length squared")
    {
        REQUIRE(math::nearly_equal(math::length_squared(a), length2, EPSILON));
    }

    SECTION("length")
    {
        REQUIRE(math::nearly_equal(math::length(a), length, EPSILON));
    }
}

TEST_CASE("Vec2 distance")
{
    constexpr math::vector2d a{5.f, 0.f};
    constexpr math::vector2d b{-1.f, 8.f};
    constexpr float distance = 10.f;
    constexpr float distance2 = distance * distance;

    SECTION("distance squared")
    {
        REQUIRE(math::nearly_equal(math::distance_squared(a, b), distance2, EPSILON));
    }

    SECTION("distance")
    {
        REQUIRE(math::nearly_equal(math::distance(a, b), distance, EPSILON));
    }
}

TEST_CASE("Vec2 normalize")
{
    constexpr math::vector2d a{12.f, -5.f};
    constexpr math::vector2d unit{.923f, -.385f};

    SECTION("normalize")
    {
        REQUIRE(math::nearly_equal(math::normalize(a), unit, 0.001f));
    }

    SECTION("safe normalize")
    {
        REQUIRE(math::nearly_equal(math::safe_normalize(a), unit, 0.001f));
    }

    SECTION("safe normalize 0 guard")
    {
        math::vector2d zero{0.f, 0.f};
        REQUIRE(math::nearly_equal(math::safe_normalize(zero), zero, EPSILON));
    }
}

// TODO: Calculate the corresponding vec2 numbers to achieve the correct output
TEST_CASE("Vec2 dot")
{
    SECTION("dot -1")
    {
        constexpr math::vector2d a{1.f, 0.f};
        constexpr math::vector2d b{-1.f, 0.f};
        REQUIRE(math::dot(a, b) == -1);
    }

    SECTION("dot 0")
    {
        constexpr math::vector2d a{1.f, 0.f};
        constexpr math::vector2d b{0.f, 1.f};
        REQUIRE(math::dot(a, b) == 0);
    }

    SECTION("dot +1")
    {
        constexpr math::vector2d a{1.f, 0.f};
        constexpr math::vector2d b{1.f, 0.f};
        REQUIRE(math::dot(a, b) == 1);
    }

    SECTION("dot random")
    {
        constexpr math::vector2d a{2.f, 3.f};
        constexpr math::vector2d b{4.f, -1.f};

        REQUIRE(math::dot(a, b) == 5);
    }
}

TEST_CASE("Vec2 random against GLM")
{
    random rng;

    for (int i = 0; i < ITERATIONS; ++i)
    {
        const float rx1 = rng.next(-10000.0f, 10000.0f);
        const float ry1 = rng.next(-10000.0f, 10000.0f);
        const float rx2 = rng.next(-10000.0f, 10000.0f);
        const float ry2 = rng.next(-10000.0f, 10000.0f);
        float rf;
        do
        {
            rf = rng.next(-10000.0f, 10000.0f);
        }
        while (rf == 0.0f);

        const math::vector2d t1{rx1, ry1};
        const math::vector2d t2{rx2, ry2};
        const glm::vec2 g1{rx1, ry1};
        const glm::vec2 g2{rx2, ry2};

        CAPTURE(i, t1, t2, rf);

        const auto t_add = t1 + t2;
        const auto g_add = g1 + g2;

        const auto t_sub = t1 - t2;
        const auto g_sub = g1 - g2;

        const auto t_mul = t1 * rf;
        const auto g_mul = g1 * rf;

        const auto t_div = t1 / rf;
        const auto g_div = g1 / rf;

        const auto t_dot = math::dot(t1, t2);
        const auto g_dot = glm::dot(g1, g2);

        const auto t_len2 = math::length_squared(t1);
        const auto g_len2 = glm::length2(g1);

        const auto t_len = math::length(t1);
        const auto g_len = glm::length(g1);

        const auto t_norm = math::normalize(t1);
        const auto g_norm = glm::normalize(g1);

        const auto t_dist2 = math::distance_squared(t1, t2);
        const auto g_dist2 = glm::distance2(g1, g2);

        const auto t_dist = math::distance(t1, t2);
        const auto g_dist = glm::distance(g1, g2);

        const auto t_min = math::min(t1, t2);
        const auto g_min = glm::min(g1, g2);

        const auto t_max = math::max(t1, t2);
        const auto g_max = glm::max(g1, g2);

        const float rx3 = rng.next(-10000.0f, 10000.0f);
        const float ry3 = rng.next(-10000.0f, 10000.0f);

        const auto t_clamp = math::clamp(math::vector2d{rx3, ry3}, t1, t2);
        const auto g_clamp = glm::clamp(glm::vec2{rx3, ry3}, g1, g2);

        CAPTURE(t_add, g_add);
        REQUIRE(math::nearly_equal(t_add, to_tiny(g_add), EPSILON));

        CAPTURE(t_sub, g_sub);
        REQUIRE(math::nearly_equal(t_sub, to_tiny(g_sub), EPSILON));

        CAPTURE(t_mul, g_mul);
        REQUIRE(math::nearly_equal(t_mul, to_tiny(g_mul), EPSILON));

        CAPTURE(t_div, g_div);
        REQUIRE(math::nearly_equal(t_div, to_tiny(g_div), EPSILON));

        CAPTURE(t_dot, g_dot);
        REQUIRE(math::nearly_equal(t_dot, g_dot, EPSILON));

        CAPTURE(t_len2, g_len2);
        REQUIRE(math::nearly_equal(t_len2, g_len2, EPSILON));

        CAPTURE(t_len, g_len);
        REQUIRE(math::nearly_equal(t_len, g_len, EPSILON));

        CAPTURE(t_norm, g_norm);
        REQUIRE(math::nearly_equal(t_norm, to_tiny(g_norm), EPSILON));

        CAPTURE(t_dist2, g_dist2);
        REQUIRE(math::nearly_equal(t_dist2, g_dist2, EPSILON));

        CAPTURE(t_dist, g_dist);
        REQUIRE(math::nearly_equal(t_dist, g_dist, EPSILON));

        CAPTURE(t_min, g_min);
        REQUIRE(math::nearly_equal(t_min, to_tiny(g_min), EPSILON));

        CAPTURE(t_max, g_max);
        REQUIRE(math::nearly_equal(t_max, to_tiny(g_max), EPSILON));

        CAPTURE(t_clamp, g_clamp);
        REQUIRE(math::nearly_equal(t_clamp, to_tiny(g_clamp), EPSILON));
    }
}
