#include <algorithm>
#include <editor/editor.h>
#include <own/drop.h>
void DropGUI()
{
    static int selected = 0;
    if (!Editor::showDrop)
        return;

    if (!ImGui::Begin("Drop Editor", &Editor::showDrop)) {
        ImGui::End();
        return;
    }

    // Navigation
    ImGui::SetNextItemWidth(100);
    ImGui::InputInt("Index", &selected);
    selected = std::clamp(selected, 0, 511);

    ImGui::Separator();

    DropData& data = Drop::drop_list[selected];

    // uint8_t fields need temporary int variables
    int type = data.type;
    int amount = data.amount;
    int left = data.left;

    ImGui::Text("Editing entry: %d", selected);

    enum ScoreType {

    };

    static const char* combo[] = {
    "POWER_UP", "HP_FRAG", "HP_UP", "BOMB_FRAG", "BOMB_UP", "FULL", "POWER", "FAITH"
            };

    int typeValue =data.type;
    if (ImGui::Combo("Type", &typeValue, combo, IM_ARRAYSIZE(combo))) {
          data.type  = static_cast<uint8_t>(typeValue);
    }

    if (ImGui::InputInt("Amount", &amount))
        data.amount = std::clamp(amount, 0, 255);

    if (ImGui::InputInt("Left", &left))
        data.left = std::clamp(left, 0, 255);

    ImGui::Separator();

    ImGui::DragFloat("Radius Min", &data.rMin, 0.01f);
    ImGui::DragFloat("Radius Max", &data.rMax, 0.01f);

    ImGui::End();
}
