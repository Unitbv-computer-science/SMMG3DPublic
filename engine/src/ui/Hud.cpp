#include "smmg/ui/Hud.h"

#if SMMG_WITH_IMGUI

#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace smmg::hud {

namespace {

ImDrawList* List()
{
    return ImGui::GetForegroundDrawList();
}

ImVec2 Add(ImVec2 a, ImVec2 b)
{
    return ImVec2(a.x + b.x, a.y + b.y);
}

} // namespace

bool WorldToScreen(const glm::vec3& world, const glm::mat4& viewProjection, ImVec2& screen)
{
    const glm::vec4 clip = viewProjection * glm::vec4(world, 1.0f);
    if (clip.w <= 1e-4f) {
        return false;
    }
    const glm::vec3 ndc = glm::vec3(clip) / clip.w;
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    screen = ImVec2((ndc.x * 0.5f + 0.5f) * size.x, (1.0f - (ndc.y * 0.5f + 0.5f)) * size.y);
    return ndc.z <= 1.0f;
}

void Label(const glm::vec3& world, const std::string& text, const glm::mat4& viewProjection, ImU32 color,
           float distance, float maxDistance)
{
    if (maxDistance > 0.0f && distance > maxDistance) {
        return;
    }
    ImVec2 p;
    if (!WorldToScreen(world, viewProjection, p)) {
        return;
    }
    const ImVec2 size = ImGui::CalcTextSize(text.c_str());
    const ImVec2 pos(p.x - 0.5f * size.x, p.y - size.y - 4.0f);
    List()->AddCircleFilled(p, 2.5f, color);
    List()->AddText(Add(pos, ImVec2(1, 1)), IM_COL32(0, 0, 0, 180), text.c_str());
    List()->AddText(pos, color, text.c_str());
}

void Gauge(const char* label, ImVec2 c, float radius, float value, float minValue, float maxValue, const char* unit,
           int majorTicks, float redFrom)
{
    ImDrawList* dl = List();
    const float a0 = glm::radians(135.0f);
    const float a1 = glm::radians(405.0f);
    auto angleOf = [&](float v) { return a0 + (a1 - a0) * std::clamp((v - minValue) / (maxValue - minValue), 0.0f, 1.0f); };
    dl->AddCircleFilled(c, radius, IM_COL32(15, 18, 24, 210), 48);
    dl->AddCircle(c, radius, IM_COL32(200, 200, 210, 255), 48, 2.0f);
    if (redFrom < maxValue) {
        dl->PathArcTo(c, radius * 0.88f, angleOf(redFrom), a1, 24);
        dl->PathStroke(IM_COL32(220, 60, 50, 255), 0, radius * 0.08f);
    }
    for (int i = 0; i <= majorTicks; ++i) {
        const float v = minValue + (maxValue - minValue) * i / majorTicks;
        const float a = angleOf(v);
        const ImVec2 dir(std::cos(a), std::sin(a));
        dl->AddLine(ImVec2(c.x + dir.x * radius * 0.78f, c.y + dir.y * radius * 0.78f),
                    ImVec2(c.x + dir.x * radius * 0.95f, c.y + dir.y * radius * 0.95f), IM_COL32(230, 230, 235, 255), 2.0f);
        if (radius > 45.0f) {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%g", std::round(v));
            const ImVec2 ts = ImGui::CalcTextSize(buf);
            dl->AddText(ImVec2(c.x + dir.x * radius * 0.6f - 0.5f * ts.x, c.y + dir.y * radius * 0.6f - 0.5f * ts.y),
                        IM_COL32(200, 200, 205, 255), buf);
        }
    }
    const float a = angleOf(value);
    dl->AddLine(c, ImVec2(c.x + std::cos(a) * radius * 0.85f, c.y + std::sin(a) * radius * 0.85f), IM_COL32(255, 140, 40, 255),
                3.0f);
    dl->AddCircleFilled(c, radius * 0.07f, IM_COL32(220, 220, 220, 255));
    char text[64];
    std::snprintf(text, sizeof(text), "%.0f %s", value, unit);
    ImVec2 ts = ImGui::CalcTextSize(text);
    dl->AddText(ImVec2(c.x - 0.5f * ts.x, c.y + radius * 0.35f), IM_COL32(255, 255, 255, 255), text);
    ts = ImGui::CalcTextSize(label);
    dl->AddText(ImVec2(c.x - 0.5f * ts.x, c.y + radius * 0.62f), IM_COL32(170, 180, 190, 255), label);
}

void AttitudeIndicator(ImVec2 c, float radius, float pitchDegrees, float rollDegrees)
{
    ImDrawList* dl = List();
    const float roll = glm::radians(rollDegrees);
    const float offset = pitchDegrees / 45.0f * radius; // 45 de grade = o raza
    const ImVec2 right(std::cos(roll), -std::sin(roll));
    const ImVec2 down(std::sin(roll), std::cos(roll));
    auto P = [&](float x, float y) { return ImVec2(c.x + right.x * x + down.x * y, c.y + right.y * x + down.y * y); };
    dl->PushClipRect(ImVec2(c.x - radius, c.y - radius), ImVec2(c.x + radius, c.y + radius), true);
    const float big = radius * 3.0f;
    dl->AddQuadFilled(P(-big, offset - big), P(big, offset - big), P(big, offset), P(-big, offset), IM_COL32(60, 120, 200, 255));
    dl->AddQuadFilled(P(-big, offset), P(big, offset), P(big, offset + big), P(-big, offset + big), IM_COL32(130, 85, 45, 255));
    dl->AddLine(P(-big, offset), P(big, offset), IM_COL32(255, 255, 255, 255), 2.0f);
    for (int deg = -30; deg <= 30; deg += 10) {
        if (deg == 0) {
            continue;
        }
        const float y = offset - deg / 45.0f * radius;
        const float w = (deg % 20 == 0) ? radius * 0.4f : radius * 0.22f;
        dl->AddLine(P(-w, y), P(w, y), IM_COL32(255, 255, 255, 200), 1.5f);
    }
    dl->PopClipRect();
    dl->AddCircle(c, radius, IM_COL32(200, 200, 210, 255), 48, 2.0f);
    // Simbolul avionului (fix).
    dl->AddLine(ImVec2(c.x - radius * 0.5f, c.y), ImVec2(c.x - radius * 0.15f, c.y), IM_COL32(255, 200, 0, 255), 3.0f);
    dl->AddLine(ImVec2(c.x + radius * 0.15f, c.y), ImVec2(c.x + radius * 0.5f, c.y), IM_COL32(255, 200, 0, 255), 3.0f);
    dl->AddCircleFilled(c, 3.0f, IM_COL32(255, 200, 0, 255));
}

void HeadingTape(ImVec2 topLeft, float width, float headingDegrees)
{
    ImDrawList* dl = List();
    const float height = 28.0f;
    const float pxPerDeg = width / 90.0f; // se vad 90 de grade
    dl->AddRectFilled(topLeft, ImVec2(topLeft.x + width, topLeft.y + height), IM_COL32(15, 18, 24, 200), 4.0f);
    dl->PushClipRect(topLeft, ImVec2(topLeft.x + width, topLeft.y + height), true);
    const float center = topLeft.x + 0.5f * width;
    const int first = static_cast<int>(std::floor((headingDegrees - 50.0f) / 10.0f)) * 10;
    for (int d = first; d <= headingDegrees + 50.0f; d += 10) {
        const float x = center + (d - headingDegrees) * pxPerDeg;
        const int norm = ((d % 360) + 360) % 360;
        const bool major = norm % 90 == 0;
        dl->AddLine(ImVec2(x, topLeft.y + height - (major ? 12.0f : 7.0f)), ImVec2(x, topLeft.y + height),
                    IM_COL32(230, 230, 235, 255), 1.5f);
        char buf[8];
        if (major) {
            const char* names[] = {"N", "E", "S", "V"};
            std::snprintf(buf, sizeof(buf), "%s", names[norm / 90]);
        } else if (norm % 30 == 0) {
            std::snprintf(buf, sizeof(buf), "%d", norm / 10);
        } else {
            continue;
        }
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        dl->AddText(ImVec2(x - 0.5f * ts.x, topLeft.y + 1.0f), major ? IM_COL32(255, 200, 0, 255) : IM_COL32(220, 220, 225, 255), buf);
    }
    dl->PopClipRect();
    dl->AddTriangleFilled(ImVec2(center - 6, topLeft.y + height + 8), ImVec2(center + 6, topLeft.y + height + 8),
                          ImVec2(center, topLeft.y + height), IM_COL32(255, 140, 40, 255));
}

void Bar(const char* label, ImVec2 topLeft, ImVec2 size, float fraction, ImU32 color)
{
    ImDrawList* dl = List();
    const ImVec2 br(topLeft.x + size.x, topLeft.y + size.y);
    dl->AddRectFilled(topLeft, br, IM_COL32(15, 18, 24, 200), 3.0f);
    dl->AddRectFilled(topLeft, ImVec2(topLeft.x + size.x * std::clamp(fraction, 0.0f, 1.0f), br.y), color, 3.0f);
    dl->AddRect(topLeft, br, IM_COL32(200, 200, 210, 255), 3.0f);
    const ImVec2 ts = ImGui::CalcTextSize(label);
    dl->AddText(ImVec2(topLeft.x + 6.0f, topLeft.y + 0.5f * (size.y - ts.y)), IM_COL32(255, 255, 255, 255), label);
}

void BeginOverlay(const char* name)
{
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->Pos);
    ImGui::SetNextWindowSize(vp->Size);
    ImGui::SetNextWindowBgAlpha(0.0f);
    ImGui::Begin(name, nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoFocusOnAppearing);
}

void EndOverlay()
{
    ImGui::End();
}

} // namespace smmg::hud

#endif
