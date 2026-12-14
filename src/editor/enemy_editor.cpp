#include <editor/editor_bez.h>
#include <editor/editor_drop.h>
#include <editor/editor_enemy.h>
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

// Coordenadas normalizadas del juego (-1 a 1)
float Enemy::mv_path_x[64][3] = {
-0.2, 0.2, 0.5,
-0.2, 0.2, 0.5,
-0.2, 0.2, 0.5,
};
float Enemy::mv_path_y[64][3] = {
0.5, 0.5, 0,
0.5, 0.5, 0,
0.5, 0.5, 0,
};
float Enemy::mv_path_t[64] = {1,.2,1};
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

    EnemyGUI();
    BezierGUI();
    DropGUI();
    ShooterGUI();
    WIPGUI();
}
