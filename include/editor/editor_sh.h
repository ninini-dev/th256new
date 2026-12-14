#include <editor/editor.h>
#include <own/shooter.h>

void ShooterGUI() {
    if (!Editor::showShooter)
        return;

    if (!ImGui::Begin("Shooter Editor", &Editor::showShooter))
    {
        ImGui::End();
        return;
    }

    static int shooterIndex = 0;
    static int difficulty = 0;

    static const char* difficulties[] = {
        "Easy", "Normal", "Hard", "Lunatic"
    };

    // Selecci�n del shooter
    ImGui::SetNextItemWidth(150);
    ImGui::InputInt("Shooter ID", &shooterIndex);
    shooterIndex = ImClamp(shooterIndex, 0, 255);

    // Selecci�n de dificultad
    ImGui::SetNextItemWidth(150);
    ImGui::Combo("Difficulty", &difficulty,
        difficulties, IM_ARRAYSIZE(difficulties));

    ShooterData& sh = sh_registry[difficulty][shooterIndex];

    ImGui::Separator();

    //================ SHOOTER =================

    if (ImGui::CollapsingHeader("Shooter Properties", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::InputScalar("Rate", ImGuiDataType_U8, &sh.rate);
        ImGui::InputScalar("Delay", ImGuiDataType_U16, &sh.delay);

        ImGui::Separator();

        ImGui::InputScalar("Amount", ImGuiDataType_U16, &sh.amount);
        ImGui::InputScalar("Spread Bullet", ImGuiDataType_U16, &sh.spreadBullet);

        ImGui::InputScalar("Bursts", ImGuiDataType_U16, &sh.bursts);
        ImGui::InputScalar("Spread Burst", ImGuiDataType_U16, &sh.spreadBurst);
    }

    //================ BULLET =================

    if (ImGui::CollapsingHeader("Bullet Properties", ImGuiTreeNodeFlags_DefaultOpen)) {
        BulletData& bt = sh.bullet;

        ImGui::DragFloat("Speed", &bt.speed, 0.01f);

        static const char* colors[] = {
    "BLACK", "D_RED", "RED", "D_MAGENTA",
    "MAGENTA", "D_BLUE", "BLUE", "D_CYAN",
    "CYAN", "D_GREEN", "GREEN", "LIME",
    "D_YELLOW", "YELLOW", "ORANGE", "WHITE"
        };

        int color = bt.color;
        if (ImGui::Combo("Color", &color, colors, IM_ARRAYSIZE(colors))) {
            bt.color = static_cast<uint8_t>(color);
        }

        ImGui::InputScalar("Type", ImGuiDataType_U8, &bt.type);

        ImGui::Checkbox("Laser", &bt.isLaser);
    }

    ImGui::End();
}