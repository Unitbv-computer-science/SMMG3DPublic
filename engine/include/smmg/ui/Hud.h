#pragma once

// Instrumente de bord si etichete desenate peste scena, cu ImGui (in OnGui).
// Coordonatele sunt in pixeli de fereastra, cu originea in coltul stanga-sus (ImGui::GetIO().DisplaySize).

#if SMMG_WITH_IMGUI

#include <imgui.h>

#include <glm/glm.hpp>

#include <string>

namespace smmg::hud {

// Proiecteaza un punct din lume pe ecran. Intoarce false daca punctul este in spatele camerei.
bool WorldToScreen(const glm::vec3& world, const glm::mat4& viewProjection, ImVec2& screen);

// Text ancorat pe un punct din lume (nume de capitale, puncte de interes, exponate).
// Nu se deseneaza daca punctul e in spatele camerei sau mai departe de maxDistance (0 = oricat).
void Label(const glm::vec3& world, const std::string& text, const glm::mat4& viewProjection,
           ImU32 color = IM_COL32(255, 255, 255, 230), float distance = 0.0f, float maxDistance = 0.0f);

// Ceas analogic (vitezometru, altimetru, turometru): arc de 270 de grade cu gradatii.
void Gauge(const char* label, ImVec2 center, float radius, float value, float minValue, float maxValue,
           const char* unit = "", int majorTicks = 10, float redFrom = 1e30f);

// Orizont artificial: cerul albastru sus, pamantul maro jos, rotite dupa ruliu si deplasate dupa tangaj.
void AttitudeIndicator(ImVec2 center, float radius, float pitchDegrees, float rollDegrees);

// Banda de directie (busola) cu N, E, S, V si gradatii la 10 grade.
void HeadingTape(ImVec2 topLeft, float width, float headingDegrees);

// Bara orizontala umpluta in proportie de 'fraction' (0..1), cu eticheta (combustibil, acceleratie, adancime).
void Bar(const char* label, ImVec2 topLeft, ImVec2 size, float fraction, ImU32 color = IM_COL32(80, 200, 120, 255));

// Fereastra transparenta pe tot ecranul in care se pot desena instrumentele cu ImGui::GetWindowDrawList().
// Apelati BeginOverlay() ... EndOverlay() in OnGui.
void BeginOverlay(const char* name = "##hud");
void EndOverlay();

} // namespace smmg::hud

#endif
