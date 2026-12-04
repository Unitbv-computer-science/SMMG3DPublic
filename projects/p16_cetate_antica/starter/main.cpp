// Proiect 16 - Cetatea antica. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class AncientCity : public smmg::Application {
public:
    AncientCity() : Application({.title = "Proiect 16 - Cetatea antica"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        ground.emplace(smmg::geometry::Grid(1200.0f, 1200.0f, 1, 1));
        // O coloana: profil rotit in jurul axei OY (baza, fus, capitel). Inaltime 1, raza 1, se scaleaza pe instanta.
        column.emplace(smmg::geometry::Lathe({{0, 0}, {1.3f, 0}, {1.0f, 0.05f}, {0.85f, 0.9f}, {1.35f, 0.96f}, {1.35f, 1.0f}, {0, 1.0f}}, 20));
        // TODO (cerinta 1): templul cu colonade, forul cu porticuri, amfiteatrul, casele.
        // TODO (cerinta 2): toate coloanele desenate instantiat (un buffer cu matricele lor, glDrawElementsInstanced).
        camera.SetPosition({-110.0f, 45.0f, 150.0f});
        camera.LookAt({0.0f, 5.0f, 0.0f});
        camera.farPlane = 4000.0f;
        controller.moveSpeed = 25.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        cycle.Update(dt);
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        scene->Begin(camera, AspectRatio(), sky, 0.0012f);
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.72f, 0.66f, 0.45f, 1.0f}, .specular = 0.0f});
        scene->Draw(*column, glm::scale(glm::mat4(1.0f), {0.9f, 10.0f, 0.9f}), {.color = {0.93f, 0.9f, 0.84f, 1.0f}});
        // TODO (cerinta 3): cerul cu ciclu zi-noapte (cycle.speed).
    }

    void OnGui() override
    {
        ImGui::Begin("Cetatea antica");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground, column;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    AncientCity app;
    return app.Run();
}
