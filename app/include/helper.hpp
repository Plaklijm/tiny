#pragma once
#include <raylib.h>
#include <raymath.h>
#include <cmath>
#include <vector>

#include "rlgl.h"
#include "tiny_math.hpp"

inline Font s_font{0};

inline void init_font()
{
    std::vector<int> codepoints;
    for (int c = 32; c < 127; ++c) codepoints.push_back(c); // normal ASCII
    codepoints.push_back(0x03B8); // θ
    codepoints.push_back(0x00B0); // °

    s_font = LoadFontEx("resources/dejavu-sans.book.ttf", 32, codepoints.data(),
                        static_cast<int>(codepoints.size()));
}

inline void unload_font() { UnloadFont(s_font); }

inline Vector2 to_raylib(const tiny::math::vector2d& v) { return Vector2{v.x, v.y}; }
inline Vector3 to_raylib(const tiny::math::vector3d& v) { return Vector3{v.x, v.y, v.z}; }
inline tiny::math::vector2d to_tiny(const Vector2& v) { return {v.x, v.y}; }
inline tiny::math::vector3d to_tiny(const Vector3& v) { return {v.x, v.y, v.z}; }
inline Vector2 to_world(const Vector2 p) { return {p.x, -p.y}; }
inline tiny::math::vector2d to_world(const tiny::math::vector2d p) { return {p.x, -p.y}; }
inline Vector2 to_math(const Vector2 p) { return {p.x, -p.y}; }

inline bool is_in_front(const tiny::math::vector3d& point, const Camera3D& camera)
{
    const tiny::math::vector3d forward = to_tiny(Vector3Normalize(camera.target - camera.position));
    const tiny::math::vector3d to_point = point - to_tiny(camera.position);
    return tiny::math::dot(forward, to_point) > 0;
}

inline void draw_line_2d(const tiny::math::vector2d& from, const tiny::math::vector2d& to, const Color color)
{
    DrawLineV(to_world(to_raylib(from)), to_world(to_raylib(to)), color);
}

inline void draw_dotted_2d(const tiny::math::vector2d& from, const tiny::math::vector2d& to, const Color color)
{
    tiny::math::vector2d delta = {to - from};
    float length = tiny::math::length(delta);

    if (length <= 0.0001f) return;

    tiny::math::vector2d dir = delta / length;

    static float dash_length = .1f, gap_length = .1f;
    float pattern_length = dash_length + gap_length;

    for (float d = 0.f; d < length; d += pattern_length)
    {
        float segment_end = fminf(d + dash_length, length);

        Vector2 p1 = {from.x + dir.x * d, from.y + dir.y * d};
        Vector2 p2 = {from.x + dir.x * segment_end, from.y + dir.y * segment_end};
        DrawLineV(to_world(p1), to_world(p2), color);
    }
}

inline void draw_vector_2d(const tiny::math::vector2d& from, const tiny::math::vector2d& to, const Color color)
{
    static float size = .5f;

    DrawLineV(to_world(to_raylib(from)), to_world(to_raylib(to)), color);

    tiny::math::vector2d dir = tiny::math::vector2d(to - from);
    float len = tiny::math::length(dir);

    if (len <= 0.0001f) return;

    dir = dir * (1.0f / len);
    tiny::math::vector2d perp = size * tiny::math::normalize(tiny::math::perp(dir));
    const auto left = to - dir * size + perp * size;
    const auto right = to - dir * size - perp * size;

    DrawLineV(to_world(to_raylib(left)), to_world(to_raylib(to)), color);
    DrawLineV(to_world(to_raylib(right)), to_world(to_raylib(to)), color);
}

inline void draw_texture_parallelogram(const Texture2D& tex, const tiny::math::vector2d o, const tiny::math::vector2d a,
                                       const tiny::math::vector2d b, const Color tint)
{
    const tiny::math::vector2d o_world = to_world(o);
    const tiny::math::vector2d a_world = to_world(a);
    const tiny::math::vector2d b_world = to_world(b);

    const tiny::math::vector2d p0 = o_world;
    const tiny::math::vector2d p1 = {o_world.x + a_world.x, o_world.y + a_world.y};
    const tiny::math::vector2d p2 = {o_world.x + a_world.x + b_world.x, o_world.y + a_world.y + b_world.y};
    const tiny::math::vector2d p3 = {o_world.x + b_world.x, o_world.y + b_world.y};

    rlDrawRenderBatchActive();
    rlDisableBackfaceCulling();
    rlSetTexture(tex.id);
    rlBegin(RL_QUADS);
    rlColor4ub(tint.r, tint.g, tint.b, tint.a);
    rlNormal3f(0.f, 0.f, 1.f);
    rlTexCoord2f(0.f, 1.f);
    rlVertex2f(p0.x, p0.y); // origin  -> image bottom-left
    rlTexCoord2f(1.f, 1.f);
    rlVertex2f(p1.x, p1.y); // a       -> bottom-right
    rlTexCoord2f(1.f, 0.f);
    rlVertex2f(p2.x, p2.y); // a + b   -> top-right
    rlTexCoord2f(0.f, 0.f);
    rlVertex2f(p3.x, p3.y); // b       -> top-left
    rlEnd();
    rlSetTexture(0);
    rlDrawRenderBatchActive();
    rlEnableBackfaceCulling();
}

inline void draw_cirlce(const tiny::math::vector2d& v, const float r, const Color color, const bool fill = true)
{
    if (fill)
        DrawCircleV(to_raylib(v), r, color);
    else
        DrawCircleLinesV(to_raylib(v), r, color);
}

inline void draw_text_2d(const char* text, const tiny::math::vector2d& pos, const Color color)
{
    DrawTextEx(s_font, text, to_world(to_raylib(pos)), .4f, .1f, color);
}

inline void draw_angle_arc(const tiny::math::vector2d& center, const tiny::math::vector2d& a,
                           const tiny::math::vector2d& b, const float radius, const Color color)
{
    const float start = -std::atan2(a.y, a.x) * RAD2DEG;
    const float delta = -std::atan2(tiny::math::cross_2d(a, b), tiny::math::dot(a, b)) * RAD2DEG;
    const int segments = tiny::math::max(8, static_cast<int>(std::abs(delta) / 4.f));

    constexpr float thickness = .1f;

    DrawRing(to_raylib(center), radius - thickness * .5f, radius + thickness * .5f, start,
             start + delta, segments, color);
}

constexpr float RADIUS_3D = .05f;
constexpr int SIDES_3D = 6;

inline void draw_line_3d(const tiny::math::vector3d& from, const tiny::math::vector3d& to, const Color color,
                         const float radius = RADIUS_3D)
{
    DrawCylinderEx(to_raylib(from), to_raylib(to), radius, radius, SIDES_3D, color);
}

inline void draw_dotted_3d(const tiny::math::vector3d& from, const tiny::math::vector3d& to, const Color color,
                           const float radius = RADIUS_3D)
{
    tiny::math::vector3d delta = {to - from};
    float length = tiny::math::length(delta);

    if (length <= 0.0001f) return;

    tiny::math::vector3d dir = delta / length;

    static float dash_length = .2f, gap_length = .2f;
    float pattern_length = dash_length + gap_length;

    for (float d = 0.f; d < length; d += pattern_length)
    {
        float segment_end = fminf(d + dash_length, length);

        Vector3 p1 = {from.x + dir.x * d, from.y + dir.y * d, from.z + dir.z * d};
        Vector3 p2 = {from.x + dir.x * segment_end, from.y + dir.y * segment_end, from.z + dir.z * segment_end};
        DrawCylinderEx(p1, p2, radius, radius, SIDES_3D, color);
    }
}

inline void draw_vector_3d(const tiny::math::vector3d& from, const tiny::math::vector3d& to, const Color color,
                           const float radius = RADIUS_3D)
{
    static float size = .5f;

    DrawCylinderEx(to_raylib(from), to_raylib(to), radius, radius, SIDES_3D, color);

    tiny::math::vector3d dir = tiny::math::vector3d(to - from);
    float len = tiny::math::length(dir);

    if (len <= 0.0001f) return;

    dir = dir * (1.0f / len);

    tiny::math::vector3d axis = std::abs(dir.x) < std::abs(dir.y)
                                    ? tiny::math::vector3d{1.0f, 0.0f, 0.0f}
                                    : tiny::math::vector3d{0.0f, 1.0f, 0.0f};

    tiny::math::vector3d perp = size * tiny::math::normalize(tiny::math::cross(dir, axis));
    const auto left = to - dir * size + perp * size;
    const auto right = to - dir * size - perp * size;

    DrawCylinderEx(to_raylib(left), to_raylib(to), radius * .25f, radius, SIDES_3D, color);
    DrawCylinderEx(to_raylib(right), to_raylib(to), radius * .25f, radius, SIDES_3D, color);
}

inline void draw_text_3d(const char* text, const tiny::math::vector3d& pos, const Camera& camera, const Color color,
                         const float scale = 1.f)
{
    if (is_in_front(pos, camera))
    {
        Vector2 pos2d = GetWorldToScreen(to_raylib(pos), camera);
        DrawTextEx(s_font, text, pos2d, 16.f * scale, 1.f * scale, color);
    }
}
