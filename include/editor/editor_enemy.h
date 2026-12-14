#include <editor/editor.h>
#include <enemy.h>
void EnemyGUI(){
    if (!Editor::showEnemy)
        return;

    if (!ImGui::Begin("Enemy Editor", &Editor::showEnemy))
    {
        ImGui::End();
        return;
    }
    static int enemyIndex = 0;

    ImGui::InputInt("Enemy ID", &enemyIndex);
    enemyIndex = ImClamp(enemyIndex, 0, 255);

    EnemyData& data = enemy_registry[enemyIndex];

    ImGui::Separator();

    ImGui::InputScalar("HP", ImGuiDataType_U64, &data.hp);
    ImGui::InputScalar("Sprite", ImGuiDataType_U64, &data.sprite);
    ImGui::InputScalar("Drop", ImGuiDataType_U64, &data.drop);

    ImGui::Separator();

    if (ImGui::Button("Spawn Enemy")) {
        new_enemy(0, 0, data);
    }

    if (ImGui::IsKeyPressed(ImGuiKey_E)) {
        new_enemy(0, 0, data);
    }

    ImGui::End();
}
