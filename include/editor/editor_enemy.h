#include <editor/editor.h>
#include <own/ecl.h>
void EnemyGUI(){
    if (!Editor::showEnemy)
        return;

    if (!ImGui::Begin("Enemy Editor", &Editor::showEnemy))
    {
        ImGui::End();
        return;
    }
    static int enemyIndex = 0;
    EnemyData& data = ecl_commands[Editor::ecl_selected].enemy;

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
