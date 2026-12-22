
#include <editor/editor_drop.h>
#include <editor/editor_sh.h>
#include <editor/editor_ecl.h>
#include <own/player.h>
#include <own/enemy.h>
#include <iostream>

int Editor::ecl_selected = -1;
namespace Editor {
    bool showBezier = false;
    bool showDrop = false;
    bool showShooter = false;
    bool showEnemy = false;
}

using namespace Enemy;

#include <editor/editor_ecl.h>
void WIPGUI() {
    ECLGUI();
}

void ImGuiLoop() {
    if (ImGui::IsKeyPressed(ImGuiKey_C)) {
        Laser::clear();
        Bullet::clear();
        Enemy::clear();
    }

    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
        ImGui::OpenPopup("Editor Menu");
    }

    if (ImGui::BeginPopup("Editor Menu")) {

        if (ImGui::MenuItem("Enemy Editor"))
            Editor::showEnemy = true;

        if (ImGui::MenuItem("Shooter Editor"))
            Editor::showShooter = true;

        if (ImGui::MenuItem("Drop Editor"))
            Editor::showDrop = true;

        if (ImGui::MenuItem("Bezier Editor"))
            Editor::showBezier = !Editor::showBezier;

        ImGui::EndPopup();
    }

    //BezierGUI();
    DropGUI();
    ShooterGUI();
    WIPGUI();
}
