#include <imgui.h>
#include <iostream>

#include "helper.hpp"
#include "tiny_experiment.hpp"

#include "io.hpp"

using namespace tiny;

class matrix33_transformation_experiment : public tiny_experiment
{
    draggable_point_3d& a;
    draggable_point_3d& b;
    draggable_point_3d& c;

    Model model;
    Shader clip;
    Matrix normalize;

public:
    explicit matrix33_transformation_experiment(experiment_context* context) : tiny_experiment(context),
                                                                               a(add_point_3d({10.f, 0.f, 0.f})),
                                                                               b(add_point_3d({0.f, 10.f, 0.f})),
                                                                               c(add_point_3d({0.f, 0.f, 10.f}))
    {
        model = LoadModel("resources/cat.glb");
        BoundingBox bb = GetModelBoundingBox(model);
        Vector3 size = Vector3Subtract(bb.max, bb.min);

        // Centre at the origin, then scale down
        normalize = MatrixMultiply(MatrixTranslate(-bb.min.x, -bb.min.y, -bb.min.z),
                                   MatrixScale(1.f / size.x, 1.f / size.y, 1.f / size.z));

        clip = LoadShader(nullptr, "resources/alpha_clip.fs");

        for (int i = 0; i < model.materialCount; ++i)
        {
            model.materials[i].shader = clip;
        }
    }

    ~matrix33_transformation_experiment() override
    {
        UnloadModel(model);
    }

    void draw() override
    {
        draw_vector_3d(m_origin_zero_3d, a.position, RED);
        draw_vector_3d(m_origin_zero_3d, b.position, GREEN);
        draw_vector_3d(m_origin_zero_3d, c.position, BLUE);

        draw_dotted_3d(a.position, a.position + b.position, YELLOW, .025f);
        draw_dotted_3d(a.position, a.position + c.position, YELLOW, .025f);
        draw_dotted_3d(b.position, b.position + a.position, YELLOW, .025f);
        draw_dotted_3d(b.position, b.position + c.position, YELLOW, .025f);
        draw_dotted_3d(c.position, c.position + a.position, YELLOW, .025f);
        draw_dotted_3d(c.position, c.position + b.position, YELLOW, .025f);
        draw_dotted_3d(a.position + b.position, a.position + b.position + c.position, YELLOW, .025f);
        draw_dotted_3d(b.position + c.position, a.position + b.position + c.position, YELLOW, .025f);
        draw_dotted_3d(c.position + a.position, a.position + b.position + c.position, YELLOW, .025f);

        const auto tmp1 = a.position;
        const auto tmp2 = b.position;
        const auto tmp3 = c.position;

        Matrix m = {
            tmp1.x, tmp2.x, tmp3.x, 0.f,
            tmp1.y, tmp2.y, tmp3.y, 0.f,
            tmp1.z, tmp2.z, tmp3.z, 0.f,
            0.f, 0.f, 0.f, 1.f
        };

        model.transform = MatrixMultiply(normalize, m);

        DrawModel(model, Vector3{0, 0, 0}, 1.f, WHITE);
    }

    void draw_screen(std::variant<Camera2D, Camera3D> camera) override
    {
        const math::matrix3x3& matrix{a.position, b.position, c.position};

        printf("%s", math::to_string(matrix).c_str());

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

        if (ImGui::BeginTable("mat", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit))
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][0]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][1]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][2]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][2]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][2]);
            ImGui::EndTable();
        }

        ImGui::End();
        ImGui::PopStyleVar(2);
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new matrix33_transformation_experiment(context);
    }
};

static int matrix33_transformation = register_experiment("matrix33", "matrix transformation 3d",
                                                         experiment_type::THREE_DIMENSIONAL,
                                                         matrix33_transformation_experiment::create);

class matrix33_axis_rotation_experiment : public tiny_experiment
{
    math::matrix3x3 matrix = math::identity<math::matrix3x3>();

    math::matrix3x3 m_x = math::identity<math::matrix3x3>();
    math::matrix3x3 m_y = math::identity<math::matrix3x3>();
    math::matrix3x3 m_z = math::identity<math::matrix3x3>();

    float rotation_x{}, rotation_y{}, rotation_z{};

    Model model;
    Shader clip;
    Matrix normalize;

public:
    explicit matrix33_axis_rotation_experiment(experiment_context* context) : tiny_experiment(context)
    {
        model = LoadModel("resources/cat.glb");
        BoundingBox bb = GetModelBoundingBox(model);
        Vector3 size = Vector3Subtract(bb.max, bb.min);

        // Centre at the origin, then scale down
        normalize = MatrixMultiply(MatrixTranslate(-bb.min.x, -bb.min.y, -bb.min.z),
                                   MatrixScale(1.f / size.x, 1.f / size.y, 1.f / size.z));

        clip = LoadShader(nullptr, "resources/alpha_clip.fs");

        for (int i = 0; i < model.materialCount; ++i)
        {
            model.materials[i].shader = clip;
        }
    }

    ~matrix33_axis_rotation_experiment() override
    {
        UnloadModel(model);
    }

    void draw() override
    {
        const auto tmp_m = matrix;
        math::vector3d a = tmp_m[0];
        math::vector3d b = tmp_m[1];
        math::vector3d c = tmp_m[2];


        draw_vector_3d(m_origin_zero_3d, a, RED);
        draw_vector_3d(m_origin_zero_3d, b, GREEN);
        draw_vector_3d(m_origin_zero_3d, c, BLUE);

        draw_dotted_3d(a, a + b, YELLOW, .025f);
        draw_dotted_3d(a, a + c, YELLOW, .025f);
        draw_dotted_3d(b, b + a, YELLOW, .025f);
        draw_dotted_3d(b, b + c, YELLOW, .025f);
        draw_dotted_3d(c, c + a, YELLOW, .025f);
        draw_dotted_3d(c, c + b, YELLOW, .025f);
        draw_dotted_3d(a + b, a + b + c, YELLOW, .025f);
        draw_dotted_3d(b + c, a + b + c, YELLOW, .025f);
        draw_dotted_3d(c + a, a + b + c, YELLOW, .025f);

        Matrix m = {
            a.x, b.x, c.x, 0.f,
            a.y, b.y, c.y, 0.f,
            a.z, b.z, c.z, 0.f,
            0.f, 0.f, 0.f, 1.f
        };

        model.transform = MatrixMultiply(normalize, m);

        DrawModel(model, Vector3{0, 0, 0}, 1.f, WHITE);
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

        if (ImGui::BeginTable("mat", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit))
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][0]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][1]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][2]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][2]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][2]);
            ImGui::EndTable();
        }

        if (ImGui::SliderAngle("rotation x", &rotation_x))
            m_x = math::rotation_x(rotation_x);
        if (ImGui::SliderAngle("rotation y", &rotation_y))
            m_y = math::rotation_y(rotation_y);
        if (ImGui::SliderAngle("rotation z", &rotation_z))
            m_z = math::rotation_z(rotation_z);

        matrix = m_x * m_y * m_z;

        ImGui::End();
        ImGui::PopStyleVar(2);
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new matrix33_axis_rotation_experiment(context);
    }
};

static int matrix33_axis_rotation = register_experiment("matrix33", "matrix axis rotation",
                                                        experiment_type::THREE_DIMENSIONAL,
                                                        matrix33_axis_rotation_experiment::create);

class matrix33_arbitrary_axis_rotation_experiment : public tiny_experiment
{
    math::matrix3x3 matrix = math::identity<math::matrix3x3>();

    draggable_point_3d& axis;
    float angle{};

    Model model;
    Shader clip;
    Matrix normalize;

public:
    explicit matrix33_arbitrary_axis_rotation_experiment(experiment_context* context) : tiny_experiment(context),
        axis(add_point_3d({1.f, 0.f, 0.f}))
    {
        model = LoadModel("resources/cat.glb");
        BoundingBox bb = GetModelBoundingBox(model);
        Vector3 size = Vector3Subtract(bb.max, bb.min);

        // Centre at the origin, then scale down
        normalize = MatrixMultiply(MatrixTranslate(-bb.min.x, -bb.min.y, -bb.min.z),
                                   MatrixScale(1.f / size.x, 1.f / size.y, 1.f / size.z));

        clip = LoadShader(nullptr, "resources/alpha_clip.fs");

        for (int i = 0; i < model.materialCount; ++i)
        {
            model.materials[i].shader = clip;
        }
    }

    ~matrix33_arbitrary_axis_rotation_experiment() override
    {
        UnloadModel(model);
    }

    void draw() override
    {
        const auto tmp_m = matrix;
        math::vector3d a = tmp_m[0];
        math::vector3d b = tmp_m[1];
        math::vector3d c = tmp_m[2];

        draw_vector_3d(m_origin_zero_3d, axis.position, PINK, .075f);

        draw_vector_3d(m_origin_zero_3d, a, RED);
        draw_vector_3d(m_origin_zero_3d, b, GREEN);
        draw_vector_3d(m_origin_zero_3d, c, BLUE);

        draw_dotted_3d(a, a + b, YELLOW, .025f);
        draw_dotted_3d(a, a + c, YELLOW, .025f);
        draw_dotted_3d(b, b + a, YELLOW, .025f);
        draw_dotted_3d(b, b + c, YELLOW, .025f);
        draw_dotted_3d(c, c + a, YELLOW, .025f);
        draw_dotted_3d(c, c + b, YELLOW, .025f);
        draw_dotted_3d(a + b, a + b + c, YELLOW, .025f);
        draw_dotted_3d(b + c, a + b + c, YELLOW, .025f);
        draw_dotted_3d(c + a, a + b + c, YELLOW, .025f);

        Matrix m = {
            a.x, b.x, c.x, 0.f,
            a.y, b.y, c.y, 0.f,
            a.z, b.z, c.z, 0.f,
            0.f, 0.f, 0.f, 1.f
        };

        model.transform = MatrixMultiply(normalize, m);

        DrawModel(model, Vector3{0, 0, 0}, 1.f, WHITE);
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

        if (ImGui::BeginTable("mat", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit))
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][0]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][0]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][1]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][1]);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[0][2]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[1][2]);
            ImGui::TableNextColumn();
            ImGui::Text("%6.2f", matrix[2][2]);
            ImGui::EndTable();
        }

        ImGui::SliderAngle("angle", &angle);

        matrix = math::rotation(math::safe_normalize(axis.position), angle);

        ImGui::End();
        ImGui::PopStyleVar(2);
    }

    static tiny_experiment* create(experiment_context* context)
    {
        return new matrix33_arbitrary_axis_rotation_experiment(context);
    }
};

static int matrix33_arbitrary_axis_rotation = register_experiment("matrix33", "matrix arbitrary axis rotation",
                                                                  experiment_type::THREE_DIMENSIONAL,
                                                                  matrix33_arbitrary_axis_rotation_experiment::create);
