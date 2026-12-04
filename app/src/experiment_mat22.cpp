#include <imgui.h>
#include <iostream>

#include "helper.hpp"
#include "tiny_experiment.hpp"

#include "io.hpp"

using namespace tiny;

class matrix22_transformation_experiment : public tiny_experiment
{
    draggable_point& a;
    draggable_point& b;
    
    math::matrix2x2 matrix;

    Texture2D texture;

public:
    explicit matrix22_transformation_experiment(experiment_context* context) : tiny_experiment(context),
                                                                               a(add_point({1.f, 0.f,})),
                                                                               b(add_point({0.f, 1.f}))
    {
        texture = LoadTexture("resources/cat.png");
    }

    ~matrix22_transformation_experiment() override
    {
        UnloadTexture(texture);
    }

    void draw() override
    {
        matrix[0] = a.position;
        matrix[1] = b.position;

        draw_texture_parallelogram(texture, m_origin_zero, matrix[0], matrix[1], ColorAlpha(WHITE, .75f));

        draw_vector_2d(m_origin_zero, matrix[0], PURPLE);
        draw_vector_2d(m_origin_zero, matrix[1], GREEN);

        draw_dotted_2d(matrix[0], matrix[0] + matrix[1], YELLOW);
        draw_dotted_2d(matrix[1], matrix[0] + matrix[1], YELLOW);
    }

    void draw_screen(std::variant<Camera2D, Camera3D> camera) override
    {
        constexpr ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoFocusOnAppearing |
            ImGuiWindowFlags_NoNav;

        const float pad = 10.f;
        const ImGuiViewport* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x - pad, vp->WorkPos.y + pad),
                                ImGuiCond_Always, ImVec2(1.f, 0.f)); // pivot: top-right corner
        ImGui::SetNextWindowBgAlpha(0.75f);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);

        ImGui::Begin("##matrix", nullptr, flags);

        if (ImGui::BeginTable("mat", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit))
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][0]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][1]);
            ImGui::EndTable();
        }

        ImGui::End();
        ImGui::PopStyleVar(2);
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new matrix22_transformation_experiment(context);
    }
};

static int matrix22_transformation = register_experiment("matrix22", "matrix transformation 2d",
                                                         experiment_type::TWO_DIMENSIONAL,
                                                         matrix22_transformation_experiment::create);


class matrix22_rotation_experiment : public tiny_experiment
{
    float rotation = 0.f;
    math::matrix2x2 matrix;

    Texture2D texture;

public:
    explicit matrix22_rotation_experiment(experiment_context* context) : tiny_experiment(context)
    {
        texture = LoadTexture("resources/cat.png");
    }

    ~matrix22_rotation_experiment() override
    {
        UnloadTexture(texture);
    }

    void draw() override
    {
        matrix = math::rotation(rotation) * 5;

        draw_texture_parallelogram(texture, m_origin_zero, matrix[0], matrix[1], ColorAlpha(WHITE, .75f));

        draw_vector_2d(m_origin_zero, matrix[0], PURPLE);
        draw_vector_2d(m_origin_zero, matrix[1], GREEN);

        draw_dotted_2d(matrix[0], matrix[0] + matrix[1], YELLOW);
        draw_dotted_2d(matrix[1], matrix[0] + matrix[1], YELLOW);
        
        std::cout << matrix << std::endl;
    }

    void draw_screen(std::variant<Camera2D, Camera3D> camera) override
    {
        constexpr ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoFocusOnAppearing |
            ImGuiWindowFlags_NoNav;

        const float pad = 10.f;
        const ImGuiViewport* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + vp->WorkSize.x - pad, vp->WorkPos.y + pad),
                                ImGuiCond_Always, ImVec2(1.f, 0.f)); // pivot: top-right corner
        ImGui::SetNextWindowBgAlpha(0.75f);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);

        ImGui::Begin("##matrix", nullptr, flags);

        if (ImGui::BeginTable("mat", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit))
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][0]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][1]);
            ImGui::EndTable();
        }

        ImGui::SliderAngle("rotation", &rotation);

        ImGui::End();
        ImGui::PopStyleVar(2);
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new matrix22_rotation_experiment(context);
    }
};

static int matrix22_rotation = register_experiment("matrix22", "matrix rotation 2d",
                                                   experiment_type::TWO_DIMENSIONAL,
                                                   matrix22_rotation_experiment::create);
