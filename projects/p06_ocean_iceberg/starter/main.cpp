// Proiect 6 - Pachebotul si aisbergul. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class Liner : public smmg::Application {
public:
    Liner() : Application({.title = "Proiect 6 - Pachebotul si aisbergul"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // TODO (cerinta 1): oceanul cu valuri (o grila mare deformata in vertex shader, de exemplu valuri Gerstner).
        sea.emplace(smmg::geometry::Grid(8000.0f, 8000.0f, 1, 1));
        // TODO (cerinta 2): pachebotul: corp, punti, 4 cosuri, catarge.
        // TODO (cerinta 3): aisbergul.
        camera.SetPosition({-220.0f, 40.0f, 300.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        camera.farPlane = 20000.0f;
        controller.moveSpeed = 60.0f;
        cycle.hours = 23.6f;
        cycle.dayOfYear = 105;
        cycle.speed = 0.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 2): vaporul inainteaza si se leagana pe valuri.
        controller.Update(GetInput(), dt);
        cycle.Recompute();
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        scene->Begin(camera, AspectRatio(), sky, 0.0006f);
        scene->Draw(*sea, glm::mat4(1.0f), {.color = {0.02f, 0.08f, 0.14f, 1.0f}, .specular = 0.8f});
        // TODO (cerinta 4): luminile vaporului noaptea (hublouri, felinare).
    }

    void OnGui() override
    {
        ImGui::Begin("Pachebot");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> sea;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Liner app;
    return app.Run();
}
