#include <algorithm>
#include <editor_mv.h>


#include "enemy.h"
using namespace Enemy;

int mv_path_init=0,mv_path_cur=0, mv_path_end =0;
int mv_path_anim = mv_path_init;
ImVec2 stPos = { 0,0 }, prevStPos = {0,0};

// Juego -> pantalla
ImVec2 toGUICoord(float x, float y, ImVec2 display_pos, ImVec2 display_size) {
    return ImVec2(
        display_pos.x + (x + 1.0f) * 0.5f * display_size.x,
        display_pos.y + (1.0f - y) * 0.5f * display_size.y
    );
}

// Pantalla -> juego

void toGameCoord(float& x, float& y, ImVec2 v,
                 ImVec2 display_pos, ImVec2 display_size) {
    x = 2.0f * (v.x - display_pos.x) / display_size.x - 1.0f;
    y = 1.0f - 2.0f * (v.y - display_pos.y) / display_size.y;
}

#include <iostream>

void BezierGUI(std::vector<MovePath>& mv_paths) {

    if (mv_paths.empty())
        return;
    Editor::MovePathGUI(mv_paths[mv_path_cur]);

    if (!Editor::showBezier)
        return;

    ImGuiViewport* viewport = ImGui::GetMainViewport();

    ImDrawList* draw_list = ImGui::GetBackgroundDrawList(viewport);

    ImVec2 dp = ImVec2(viewport->Pos.x + 100, viewport->Pos.y + 100);
    ImVec2 ds = ImVec2(800, 800);

    ImVec2 mouse_pos = ImGui::GetIO().MousePos;

    static int active_point = -1;

    const float grab_radius = 12.0f;

    mv_path_cur +=
        ImGui::IsKeyPressed(ImGuiKey_K)
        - ImGui::IsKeyPressed(ImGuiKey_J);

    mv_path_cur = std::max(
        0,
        std::min(
            mv_path_cur,
            (int)mv_paths.size()-1)
    );

    auto* mv_c = std::get_if<BezPath>(&mv_paths[mv_path_cur]);
    if (!mv_c) return;

    for (mv_path_init = mv_path_cur;
         mv_path_init > 0 && std::get_if<BezPath>(&mv_paths[mv_path_init - 1]);
         mv_path_init--);

    for (mv_path_end = mv_path_cur + 1;
     mv_path_end < mv_paths.size() &&
     std::get_if<BezPath>(&mv_paths[mv_path_end]);
     mv_path_end++);

    if (BezPath* bez = std::get_if<BezPath>(&mv_paths[mv_path_cur]))
    {
        // Convertir los puntos del juego a pantalla
        ImVec2 gui_pts[4];

        ImVec2 p0 = stPos;

        for (int i = mv_path_init; i < mv_path_cur; i++) {
            BezPath& mv_i = std::get<BezPath>(mv_paths[i]);
            p0.x += mv_i.x[2];
            p0.y += mv_i.y[2];
        }

        gui_pts[0] = toGUICoord(p0.x, p0.y,dp, ds);

        for (int i = 1; i < 4; i++) {
            gui_pts[i] = toGUICoord(
                p0.x +  bez->x[i - 1],
                p0.y +  bez->y[i - 1],
                dp,ds
            );
        }

        // Detectar selecci�n y movimiento
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            active_point = -1;

            for (int i = 0; i < 4; i++) {
                float dx = mouse_pos.x - gui_pts[i].x;
                float dy = mouse_pos.y - gui_pts[i].y;

                if (dx * dx + dy * dy <= grab_radius * grab_radius) {
                    active_point = i;
                    break;
                }
            }
        }

        if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && active_point != -1) {
            if (active_point != 0) {
                float x = p0.x;
                float y = p0.y;

                toGameCoord(x, y, mouse_pos, dp, ds);

                bez->x[active_point - 1] = x - p0.x;
                bez->y[active_point - 1] = y - p0.y;

                if (ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
                    if (active_point == 1&&mv_path_cur!=mv_path_init) {
                        BezPath& mv_i = std::get<BezPath>(mv_paths[mv_path_cur - 1]);
                        mv_i.x[1] = mv_i.x[2] - x + p0.x;
                        mv_i.y[1] = mv_i.y[2] - y + p0.y;
                    }else if (active_point == 2 && mv_path_cur + 1 < mv_path_end) {
                        BezPath& mv_i = std::get<BezPath>(mv_paths[mv_path_cur + 1]);
                        mv_i.x[0] = bez->x[2] - x + p0.x;
                        mv_i.y[0] = bez->y[2] - y + p0.y;
                    }
                }
            }
            else {
                ImVec2 old_p0 = p0;

                toGameCoord(p0.x, p0.y, mouse_pos,dp, ds);

                float dx = p0.x - old_p0.x;
                float dy = p0.y - old_p0.y;

                if (!ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
                    for (int i = 0; i < 3; i++) {
                        bez->x[i] -= dx;
                        bez->y[i] -= dy;
                    }
                }

                if (mv_path_cur == 0) {
                    stPos = p0;
                }
                else {
                    BezPath& mv_i = std::get<BezPath>(mv_paths[mv_path_cur - 1]);
                    mv_i.x[2] += dx;
                    mv_i.y[2] += dy;
                }
            }
        }

        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            active_point = -1;
        }

        prevStPos = stPos;
        for (size_t i = mv_path_init; i < mv_path_end; i++)
        {
            gui_pts[0] = toGUICoord(prevStPos.x, prevStPos.y, dp,ds);
            for (size_t j = 1; j < 4; j++)
            {
                BezPath& mv_i = std::get<BezPath>(mv_paths[i]);
                gui_pts[j] = toGUICoord(
                    mv_i.x[j-1] + prevStPos.x,
                    mv_i.y[j-1] + prevStPos.y,
                    dp, ds
                );
            }

            if (i == mv_path_cur) {
                // L�neas de control
                draw_list->AddLine(
                    gui_pts[0], gui_pts[1],
                    IM_COL32(150, 150, 150, 180), 1.5f
                );

                draw_list->AddLine(
                    gui_pts[2], gui_pts[3],
                    IM_COL32(150, 150, 150, 180), 1.5f
                );
                // Puntos de control
                for (int j = 0; j < 4; j++) {
                    ImU32 color = (j == 0 || j == 3)
                                      ? IM_COL32(255, 50, 50, 255)
                                      : IM_COL32(50, 255, 50, 255);

                    float radius = (active_point == j) ? 8.0f : 5.0f;

                    draw_list->AddCircleFilled(
                        gui_pts[j],
                        radius,
                        color
                    );
                }
            }

            // Curva B�zier
            draw_list->AddBezierCubic(
                gui_pts[0],
                gui_pts[1],
                gui_pts[2],
                gui_pts[3],
                IM_COL32(255, 215, 0, 255),
                4.0f
            );

            BezPath& mv_i = std::get<BezPath>(mv_paths[i]);

            prevStPos = ImVec2(
                prevStPos.x + mv_i.x[2],
                prevStPos.y + mv_i.y[2]
            );
        }
        BezPath& mv_i = std::get<BezPath>(mv_paths[mv_path_anim]);
        static float editor_time = 0;
        editor_time += 1.0 / 60.0/mv_i.t;

        if (editor_time > 1) {
            editor_time -= 1;
            mv_path_anim++;
            if (mv_path_anim == mv_path_end)
                mv_path_anim = mv_path_init;
        }


        prevStPos = stPos;
        for (size_t i = mv_path_init; i < mv_path_anim; i++)
        {
            BezPath& mv_i = std::get<BezPath>(mv_paths[i]);
            prevStPos = ImVec2(
                prevStPos.x + mv_i.x[2],
                prevStPos.y + mv_i.y[2]
            );
        }
    }
    else
        return;
}
