#pragma once

#include <algorithm>
#include <vector>
#include <editor/editor.h>
#include <own/mvPath.h>

namespace Editor {
    inline void MovePathGUI(MovePath& path) {

        if (BezPath* bez = std::get_if<BezPath>(&path)) {
            ImGui::Text("Type: Bezier Path");

            if (ImGui::CollapsingHeader("Control Points", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::InputFloat3("X coordinates", bez->x);
                ImGui::InputFloat3("Y coordinates", bez->y);
            }

            ImGui::Separator();
            ImGui::InputFloat("Duration", &bez->t, 0.01f);
        }
        else if (CircPath* circ = std::get_if<CircPath>(&path)) {
            ImGui::Text("Type: Circular Path");

            if (ImGui::CollapsingHeader("Orbit", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::InputFloat("Radius", &circ->r, 0.01f);
                ImGui::InputFloat("Radial velocity", &circ->g, 0.001f);
                ImGui::InputFloat("Angular velocity", &circ->v, 0.01f);
            }

            ImGui::Separator();

            if (ImGui::CollapsingHeader("Center", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::InputFloat("Center X", &circ->c_x, 0.01f);
                ImGui::InputFloat("Center Y", &circ->c_y, 0.01f);
            }

            ImGui::Separator();
            ImGui::InputFloat("Offset per instance", &circ->off_p_ins, 0.001f);
        }
    }
}