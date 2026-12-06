#include "smmg/ui/SimulationPanel.h"

#if SMMG_WITH_IMGUI

#include <imgui.h>

namespace smmg::ui {

SimulationAction SimulationPanel(const char* title, SimulationControls& c, std::initializer_list<Statistic> statistics)
{
    SimulationAction action = SimulationAction::None;
    ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(300.0f, 0.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin(title)) {
        ImGui::BeginDisabled(c.running);
        if (ImGui::Button("Start")) {
            c.running = true;
            action = SimulationAction::Start;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::BeginDisabled(!c.running);
        if (ImGui::Button("Pauza")) {
            c.running = false;
            action = SimulationAction::Pause;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Reset")) {
            action = SimulationAction::Reset;
        }
        ImGui::SliderFloat("Viteza", &c.speed, c.minSpeed, c.maxSpeed, "%.1fx", ImGuiSliderFlags_Logarithmic);

        if (statistics.size() > 0 &&
            ImGui::BeginTable("##stats", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV)) {
            for (const Statistic& s : statistics) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(s.first.c_str());
                ImGui::TableSetColumnIndex(1);
                ImGui::TextUnformatted(s.second.c_str());
            }
            ImGui::EndTable();
        }
    }
    ImGui::End();
    return action;
}

} // namespace smmg::ui

#endif
