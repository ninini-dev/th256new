#pragma once

#include <editor/editor.h>
#include <own/ecl.h>

#include <imgui.h>
#include <own/ecl.h>
#include <algorithm>
#include <cstdio>
#include <string>
std::vector<ECL> ecl_commands;
static int ecl_selected = -1;
void ECLGUI() {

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

    if (ImGui::Button("Delete") &&
        ecl_selected >= 0 &&
        ecl_selected < (int)ecl_commands.size()) {

        ecl_commands.erase(ecl_commands.begin() + ecl_selected);
        ecl_selected = -1;
    }

    ImGui::Separator();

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

        ImGui::Text("Command %d", ecl_selected);
        ImGui::Separator();

        // Enemy
        if (ImGui::BeginCombo("Enemy",
            std::to_string(cmd.enemy).c_str())) {

            for (size_t i = 0; i < 10; ++i) {

                char name[32];
                sprintf_s(name, "Enemy %zu", i);

                if (ImGui::Selectable(name, cmd.enemy == i))
                    cmd.enemy = (uint16_t)i;
            }

            ImGui::EndCombo();
        }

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

        ImGui::Separator();

        // Spawn mode
        ImGui::Checkbox("Random spawn", &cmd.spawnMode);

        ImGui::Separator();

        ImGui::Text("Spawn positions: %zu", cmd.spawn.size());

        for (int i = 0; i < (int)cmd.spawn.size(); ++i) {

            ImGui::PushID(i);

            ImGui::Text("Position %d", i);

            ImGui::DragFloat2(
                "XY",
                &cmd.spawn[i].x,
                0.005f,
                -1.0f,
                1.0f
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