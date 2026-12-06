#pragma once

// Panoul de control al unei simulari (trafic, depozit, lupta, vreme), desenat cu ImGui in OnGui:
// butoane Start / Pauza / Reset, viteza simularii si un tabel de statistici.
//
//   smmg::ui::SimulationControls sim;
//   void OnUpdate(float dt) override { Step(sim.Delta(dt)); }   // 0 cand simularea e oprita
//   void OnGui() override {
//       if (smmg::ui::SimulationPanel("Trafic", sim, {{"Vehicule", std::to_string(cars.size())},
//                                                     {"Viteza medie", std::format("{:.1f} km/h", avg)}})
//           == smmg::ui::SimulationAction::Reset) { Reset(); }
//   }

#if SMMG_WITH_IMGUI

#include <initializer_list>
#include <string>
#include <utility>

namespace smmg::ui {

struct SimulationControls {
    bool running = false;
    float speed = 1.0f;     // multiplicatorul timpului simulat
    float minSpeed = 0.1f;
    float maxSpeed = 10.0f;

    // Timpul simulat pentru un cadru: deltaTime * speed, sau 0 cand simularea e oprita.
    float Delta(float deltaTime) const { return running ? deltaTime * speed : 0.0f; }
};

enum class SimulationAction { None, Start, Pause, Reset };

using Statistic = std::pair<std::string, std::string>; // nume, valoare formatata

// Deseneaza fereastra si intoarce butonul apasat in acest cadru. Start si Pauza modifica si controls.running.
SimulationAction SimulationPanel(const char* title, SimulationControls& controls,
                                 std::initializer_list<Statistic> statistics = {});

} // namespace smmg::ui

#endif
