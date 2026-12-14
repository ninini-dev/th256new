#pragma once

#include <imgui.h>
#include <imgui_internal.h>
void ImGuiLoop();


namespace Editor {
    extern bool showBezier;
    extern bool showDrop;
    extern bool showShooter;
    extern bool showEnemy;
    extern int ecl_selected;
}