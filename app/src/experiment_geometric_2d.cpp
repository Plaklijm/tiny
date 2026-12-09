#include "helper.hpp"
#include "tiny_experiment.hpp"

#include "geometric.hpp"
#include "io.hpp"

using namespace tiny;

class aabb2d_overlap_experiment : public tiny_experiment
{
    math::aabb2d a_aabb{};
    math::aabb2d b_aabb{};

    draggable_point& pos;

public:
    explicit aabb2d_overlap_experiment(experiment_context* context) : tiny_experiment(context),
                                                                      pos(add_point({10, 10}))
    {
        a_aabb = create_aabb_center(m_origin_zero, {2, 2});
        b_aabb = create_aabb_center(pos.position, {2, 2});
    }

    void draw() override
    {
        a_aabb = math::move_center(a_aabb, m_origin_zero);
        b_aabb = math::move_center(b_aabb, pos.position);

        const auto color = math::overlaps(a_aabb, b_aabb) ? GREEN : RED;
        draw_aabb_2d(a_aabb, color, false);
        draw_aabb_2d(b_aabb, color, false);

        const float below = std::min(a_aabb.min.y, b_aabb.min.y) - 1.f;
        const float left = std::min(a_aabb.min.x, b_aabb.min.x) - 1.f;

        draw_projection(a_aabb, b_aabb, 0, below, .3f); // X axis
        draw_projection(a_aabb, b_aabb, 1, left, .3f); // Y axis
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new aabb2d_overlap_experiment(context);
    }
};

static int aabb2d_overlap = register_experiment("geometric 2d", "aabb overlap",
                                                experiment_type::TWO_DIMENSIONAL,
                                                aabb2d_overlap_experiment::create);

class circle_overlap_experiment : public tiny_experiment
{
    math::circle a_circle{};
    math::circle b_circle{};

    draggable_point& pos;

public:
    explicit circle_overlap_experiment(experiment_context* context) : tiny_experiment(context),
                                                                      pos(add_point({10, 10}))
    {
        a_circle = {m_origin_zero, 2};
        b_circle = {pos.position, 2};
    }

    void draw() override
    {
        a_circle = math::move_center(a_circle, m_origin_zero);
        b_circle = math::move_center(b_circle, pos.position);

        const bool hit = math::overlaps(a_circle, b_circle);
        const Color color = hit ? GREEN : RED;
        draw_circle(a_circle.center, a_circle.radius, color, false);
        draw_circle(b_circle.center, b_circle.radius, color, false);

        const auto delta = b_circle.center - a_circle.center;
        const float distance = math::length(delta);
        const float radii = a_circle.radius + b_circle.radius;
        const float depth = radii - distance; // > 0: overlap, < 0: gap, 0: touching

        draw_vector_2d(a_circle.center, b_circle.center, BLUE);

        // Only draw the radius lines when there's a direction to draw them in
        if (distance > 0.0001f)
        {
            const auto dir = delta / distance;
            const auto side = math::perp(dir) * .15f; // small sideways shift so lines don't hide each other

            // Where each circle's edge crosses the line between the centres
            const auto a_tip = a_circle.center + dir * a_circle.radius;
            const auto b_tip = b_circle.center - dir * b_circle.radius;

            draw_line_2d(a_circle.center, a_tip, color);
            draw_line_2d(b_circle.center, b_tip, color);

            if (depth < 0.f)
                draw_dotted_2d(a_tip + side, b_tip + side, YELLOW); // the gap between the edges
            else
                draw_line_2d(b_tip + side, a_tip + side, ORANGE);   // the piece where they overlap
        }

        // Measuring line above the centres, with the numbers above it
        const math::vector2d offset{0.f, 1.f};
        draw_measure_2d(a_circle.center + offset, b_circle.center + offset, offset * .25f, PURPLE);

        draw_text_2d(std::format("dist {:.2f}  radii {:.2f}  depth {:+.2f}", distance, radii, depth).c_str(),
                     (a_circle.center + b_circle.center) * .5f + offset * 1.5f, RAYWHITE);
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new circle_overlap_experiment(context);
    }
};

static int circle_overlap = register_experiment("geometric 2d", "circle overlap",
                                                experiment_type::TWO_DIMENSIONAL,
                                                circle_overlap_experiment::create);
