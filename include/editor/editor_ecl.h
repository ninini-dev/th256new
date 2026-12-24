#pragma once

#include <editor/editor.h>
#include <editor/editor_file.h>
#include <editor/editor_bez.h>
#include <own/ecl.h>

#include <imgui.h>
#include <own/ecl.h>
#include <algorithm>
#include <cstdio>
#include <string>
using namespace Editor;

void WIPGUI(std::vector<MovePath>& mv_paths)
{

    if (ImGui::IsKeyPressed(ImGuiKey_KeypadAdd))
    {
        clearAllEntities();
        if (!ImGui::IsKeyDown(ImGuiKey_LeftCtrl))
        {
            BezPath b={0,0,0,0,0,0,1};
            mv_paths.push_back(b);
        }else{
            CircPath b={1,1,1,0,0,0};
            mv_paths.push_back(b);
        }
    }
    if (ImGui::IsKeyPressed(ImGuiKey_KeypadSubtract)&&mv_paths.size()>0)mv_paths.pop_back();
}

void ECLGUI() {
    if (!Editor::showEnemy)
        return;

    if (!ImGui::Begin("ECL Editor")) {
        ImGui::End();
        return;
    }

    // Toolbar
    if (ImGui::Button("+ Command")) {
        ecl_commands.emplace_back();
        ecl_selected = (int)ecl_commands.size() - 1;
    }

    ImGui::SameLine();
    if (ImGui::Button("Save ECL"))
        saveECL("res/ecl/stage1.ecl");

    ImGui::SameLine();
    if (ImGui::Button("Load ECL"))
        loadECL("res/ecl/stage1.ecl");
    // Lista de comandos
    ImGui::BeginChild("ECL_List", ImVec2(150, 0), true);

    for (int i = 0; i < (int)ecl_commands.size(); ++i) {

        char label[32];
        sprintf_s(label, "Command %d", i);

        if (ImGui::Selectable(label, ecl_selected == i))
            ecl_selected = i;
    }

    ImGui::EndChild();

    ImGui::SameLine();

    // Editor del comando
    ImGui::BeginChild("ECL_Properties", ImVec2(0, 0), true);

    if (ecl_selected >= 0 &&
        ecl_selected < (int)ecl_commands.size()) {

        ECL& cmd = ecl_commands[ecl_selected];

        WIPGUI(cmd.paths);
        BezierGUI(cmd.paths);

        ImGui::Text("Command %d", ecl_selected);
        ImGui::Separator();


        EnemyData& data = ecl_commands[Editor::ecl_selected].enemy;

        ImGui::InputScalar("HP", ImGuiDataType_U64, &data.hp);
        ImGui::InputScalar("Sprite", ImGuiDataType_U64, &data.sprite);
        ImGui::InputScalar("Drop", ImGuiDataType_U64, &data.drop);

        ImGui::Separator();

        if (ImGui::Button("Spawn Enemy")) {
            new_enemy(0, 0, data,cmd.paths);
        }

        if (ImGui::IsKeyPressed(ImGuiKey_E)) {
            new_enemy(0, 0, data,cmd.paths);
        }
        if (ImGui::IsKeyPressed(ImGuiKey_R)) {
            ECLLoad();
        }

        ImGui::SameLine();

        if (ImGui::Button("Delete") &&
            ecl_selected >= 0 &&
            ecl_selected < (int)ecl_commands.size()) {

            ecl_commands.erase(ecl_commands.begin() + ecl_selected);
            ecl_selected = -1;
            clearAllEntities();
            ECLLoad();
            }

        ImGui::Separator();

        // Amount
        int amount = cmd.amount;

        if (ImGui::InputInt("Amount", &amount))
            cmd.amount = (uint16_t)std::clamp(amount, 1, 65535);

        // Delay
        int delay = (int)cmd.delay;

        if (ImGui::InputInt("Delay", &delay))
            cmd.delay = (uint32_t)std::max(delay, 0);

        // Shooter
        int shooter = cmd.shooter;

        if (ImGui::InputInt("Shooter", &shooter))
            cmd.shooter = (uint16_t)std::clamp(shooter, 0, 65535);

        int time = cmd.time;

        if (ImGui::InputInt("Time", &time))
            cmd.time = (uint16_t)std::clamp(time, 0, 65535);

        ImGui::Separator();

        // Spawn mode
        ImGui::Checkbox("Random spawn", &cmd.spawnMode);

        ImGui::Separator();

        ImGui::Text("Spawn positions: %zu", cmd.spawn.size());

        for (int i = 0; i < (int)cmd.spawn.size(); ++i) {

            ImGui::PushID(i);

            ImGui::Text("Position %d", i);

            ImGui::InputFloat2(
                "XY",
                &cmd.spawn[i].x,
                "%.3f"
            );

            ImGui::SameLine();

            if (ImGui::Button("X")) {
                cmd.spawn.erase(cmd.spawn.begin() + i);
                ImGui::PopID();
                break;
            }

            ImGui::PopID();
        }

        if (ImGui::Button("+ Spawn position"))
            cmd.spawn.emplace_back(0.0f, 0.9f);

    }
    else {
        ImGui::TextDisabled("Select a command.");
    }

    ImGui::EndChild();
    ImGui::End();
}