#include <algorithm>
#include <editor/editor.h>

#include "enemy.h"
using namespace Enemy;

int mv_path_init=0,mv_path_cur=0;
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

    if (!Editor::showBezier)
        return;

    bool remem=false;
    if (ImGui::IsKeyPressed(ImGuiKey_KeypadAdd))
    {
        mv_paths.push_back({0,0,0,0,0,0,1});
        remem=true;
    }

    if (mv_paths.empty())
        return;

    if (ImGui::IsKeyPressed(ImGuiKey_KeypadSubtract)&&mv_paths.size()>0)
    {
        mv_path_cur= std::clamp(mv_path_cur,0,(int)mv_paths.size()-1);
        mv_paths.pop_back();
        remem=true;
    }
    if (remem){
        Enemy::clear();
        Bullet::clear();
        Laser::clear();
        ECLLoad();
        return;
    }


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
        mv_path_init,
        std::min(
            mv_path_cur,
            mv_path_init+(int)mv_paths.size()-1)
    );

    // Convertir los puntos del juego a pantalla
    ImVec2 gui_pts[4];

    ImVec2 p0 = stPos;

    for (int i = mv_path_init; i < mv_path_cur; i++) {
        p0.x += mv_paths[i].x[2];
        p0.y += mv_paths[i].y[2];
    }

    gui_pts[0] = toGUICoord(p0.x, p0.y,dp, ds);

    for (int i = 1; i < 4; i++) {
        gui_pts[i] = toGUICoord(
            p0.x +  mv_paths[mv_path_cur].x[i - 1],
            p0.y +  mv_paths[mv_path_cur].y[i - 1],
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

            mv_paths[mv_path_cur].x[active_point - 1] = x - p0.x;
            mv_paths[mv_path_cur].y[active_point - 1] = y - p0.y;

            if (ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
                if (active_point == 1&&mv_path_cur!=mv_path_init) {
                    mv_paths[mv_path_cur - 1].x[1] =
                        mv_paths[mv_path_cur - 1].x[2]
                        - x + p0.x;
                    mv_paths[mv_path_cur - 1].y[1] =
                        mv_paths[mv_path_cur - 1].y[2]
                        - y + p0.y;
                }else if (active_point == 2 && mv_path_cur < mv_path_init+mv_paths.size()-1) {
                    mv_paths[mv_path_cur + 1].x[0] =
                        mv_paths[mv_path_cur].x[2] - x + p0.x;

                    mv_paths[mv_path_cur + 1].y[0] =
                        mv_paths[mv_path_cur].y[2] - y + p0.y;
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
                    mv_paths[mv_path_cur].x[i] -= dx;
                    mv_paths[mv_path_cur].y[i] -= dy;
                }
            }

            if (mv_path_cur == 0) {
                stPos = p0;
            }
            else {
                mv_paths[mv_path_cur - 1].x[2] += dx;
                mv_paths[mv_path_cur - 1].y[2] += dy;
            }
        }
    }

    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
        active_point = -1;
    }

    prevStPos = stPos;
    for (size_t i = mv_path_init; i < mv_paths.size(); i++)
    {
        gui_pts[0] = toGUICoord(prevStPos.x, prevStPos.y, dp,ds);
        for (size_t j = 1; j < 4; j++)
        {
            gui_pts[j] = toGUICoord(
                mv_paths[i].x[j-1] + prevStPos.x,
                mv_paths[i].y[j-1] + prevStPos.y,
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
        prevStPos = ImVec2(
            prevStPos.x + mv_paths[i].x[2],
            prevStPos.y + mv_paths[i].y[2]
        );
    }

    prevStPos = stPos;
    for (size_t i = mv_path_init; i < mv_paths.size(); i++)
    {
        prevStPos = ImVec2(
            prevStPos.x + mv_paths[i].x[2],
            prevStPos.y + mv_paths[i].y[2]
        );
    }
}
