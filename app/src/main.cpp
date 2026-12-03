#include <iostream>

#include "tiny_experiment.hpp"
#include <raymath.h>
#include <rlgl.h>

#include "helper.hpp"
#include "tiny_app.h"

#include "imgui.h"
#include "rlImGui.h"

#include "io.hpp"

using namespace tiny;

static experiment_context s_context{};

int main()
{
    //math::matrix3x3 a{math::vector3d(1.f, -5.f, 3.f), math::vector3d(0.f, -2.f, 6.f), math::vector3d(7.f, 2.f, -4.f)};
    //math::matrix3x3 b{-8.f, 6.f, 1.f, 7.f, 0.f, -3.f, 2.f, 4.f, 5.f};
    //std::cout << b * a << std::endl;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(s_context.screen_width, s_context.screen_height, s_context.title.c_str());
    rlDisableBackfaceCulling();
    rlImGuiSetup(true);
    ChangeDirectory(GetApplicationDirectory());

    init_font();

    select_experiment(&s_context, s_context.experiment_index);

    tiny_app_2d app_2d;
    tiny_app_3d app_3d;

    while (!WindowShouldClose())
    {
        if (s_context.should_switch)
        {
            select_experiment(&s_context, s_context.new_experiment_index);
            s_context.should_switch = false;
        }

        tiny_app* app = s_context.type == experiment_type::TWO_DIMENSIONAL
                            ? static_cast<tiny_app*>(&app_2d)
                            : static_cast<tiny_app*>(&app_3d);
        app->update_camera();

        app->update(s_context);

        BeginDrawing();
        ClearBackground({ 40, 40, 40, 255 } );

        app->draw(s_context);

        rlImGuiBegin();
        app->draw_ui(&s_context);
        rlImGuiEnd();

        EndDrawing();
    }

    unload_font();
    rlImGuiShutdown();
    CloseWindow();

    return 0;
}
