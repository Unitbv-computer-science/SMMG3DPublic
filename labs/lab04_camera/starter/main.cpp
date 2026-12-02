// Laborator 4 - Camera interactiva
//
// Clasa smmg::Camera din engine calculeaza matricile si axele (Position, Forward, Right, Up,
// Rotate, LookAt, Reset, fovDegrees). Voi scrieti controlul ei: cautati TODO.
// Cerintele complete sunt in README.md.
//
// Taste: Esc iese din aplicatie, F5 reincarca shaderele.

#include <smmg/smmg.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

namespace {

const std::array<glm::vec3, 9> kColors = {{
    {0.90f, 0.20f, 0.20f}, {0.20f, 0.80f, 0.30f}, {0.25f, 0.45f, 0.95f},
    {0.95f, 0.80f, 0.20f}, {0.95f, 0.95f, 0.95f}, {0.80f, 0.30f, 0.90f},
    {0.20f, 0.85f, 0.85f}, {0.95f, 0.55f, 0.15f}, {0.55f, 0.55f, 0.55f},
}};

// Controlul camerei scris in laborator (engine-ul are si el smmg::CameraController, gata facut).
class MyCameraController {
public:
    explicit MyCameraController(smmg::Camera& camera) : camera(camera) {}

    void Update(const smmg::Input& input, float deltaTime)
    {
        // TODO (cerinta 1): W/S inainte/inapoi (camera.Forward()), A/D stanga/dreapta (camera.Right()),
        // Q/E jos/sus (axa OY a lumii). Distanta parcursa intr-un cadru este moveSpeed * deltaTime,
        // de 4 ori mai mare cu Shift tinut apasat. Folositi input.IsKeyDown(GLFW_KEY_W) etc.

        // TODO (cerinta 2): tasta R (input.WasKeyPressed) readuce camera la starea initiala
        // (camera.Reset()) si FOV-ul la 45 de grade.

        // TODO (cerinta 3): cat timp butonul drept al mouse-ului este apasat (GLFW_MOUSE_BUTTON_RIGHT),
        // rotiti camera cu input.MouseDelta() * mouseSensitivity (camera.Rotate(yaw, pitch)).
        // Atentie: pe ecran y creste in jos. Ignorati mouse-ul cand input.GuiWantsMouse().

        // TODO (cerinta 4): rotita (input.ScrollDelta().y) modifica camera.fovDegrees, intre 10 si 90.
        (void)input;
        (void)deltaTime;
    }

    float moveSpeed = 3.0f;
    float mouseSensitivity = 0.15f;

private:
    smmg::Camera& camera;
};

} // namespace

class Lab04 : public smmg::Application {
public:
    Lab04() : Application({.title = "Lab 4 - Camera interactiva"}) {}

private:
    void OnInit() override
    {
        shader = smmg::gl::Shader(smmg::paths::Lab("shaders/simple.vert"), smmg::paths::Lab("shaders/simple.frag"));
        cube.emplace(smmg::geometry::Box(0.8f, 0.8f, 0.8f));
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float deltaTime) override
    {
        const smmg::Input& input = GetInput();
        // TODO (cerinta 6): tasta P comuta camera.projection intre Perspective si Orthographic.
        // TODO (cerinta 5): cand 'orbit' este activ (tasta O), camera se misca pe un cerc de raza
        // orbitRadius, la inaltimea orbitHeight, in jurul originii, si priveste mereu spre cubul din
        // centru (camera.LookAt). Altfel, camera este controlata de MyCameraController.
        controller.Update(input, deltaTime);
    }

    void OnRender() override
    {
        shader.Use();
        shader.Set("uView", camera.ViewMatrix());
        shader.Set("uProjection", camera.ProjectionMatrix(AspectRatio()));
        for (int i = 0; i < 9; ++i) {
            smmg::Transform t;
            t.position = {static_cast<float>(i % 3 - 1) * 1.6f, 0.0f, static_cast<float>(i / 3 - 1) * 1.6f};
            t.SetEulerDegrees({0.0f, 15.0f * static_cast<float>(i), 0.0f});
            shader.Set("uModel", t.Matrix());
            shader.Set("uColor", kColors[i]);
            cube->Draw();
        }
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 4", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("WASD/QE: miscare, Shift: repede, click dreapta + mouse: rotire");
        ImGui::Text("Rotita: zoom, R: resetare, O: orbita, P: proiectie");
        const glm::vec3 p = camera.Position();
        ImGui::Text("Pozitie (%.2f, %.2f, %.2f)", p.x, p.y, p.z);
        ImGui::Text("Yaw %.1f, pitch %.1f, FOV %.1f", camera.Yaw(), camera.Pitch(), camera.fovDegrees);
        ImGui::SeparatorText("5. Orbita");
        ImGui::Checkbox("Orbita", &orbit);
        ImGui::SliderFloat("Raza", &orbitRadius, 2.0f, 15.0f);
        ImGui::SliderFloat("Inaltime", &orbitHeight, -5.0f, 10.0f);
        ImGui::SliderFloat("Viteza", &orbitSpeed, -2.0f, 2.0f);
        ImGui::SeparatorText("Control");
        ImGui::SliderFloat("Viteza de deplasare", &controller.moveSpeed, 0.5f, 10.0f);
        ImGui::SliderFloat("Sensibilitate mouse", &controller.mouseSensitivity, 0.02f, 0.5f);
        ImGui::End();
    }

    smmg::gl::Shader shader;
    std::optional<smmg::Mesh> cube;
    smmg::Camera camera{{0.0f, 2.0f, 6.0f}, -90.0f, -18.0f};
    MyCameraController controller{camera};
    bool orbit = false;
    float orbitAngle = 0.0f;
    float orbitRadius = 6.0f;
    float orbitHeight = 2.5f;
    float orbitSpeed = 0.6f;
};

int main()
{
    Lab04 app;
    return app.Run();
}
