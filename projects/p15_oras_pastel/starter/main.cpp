// Proiect 15 - Orasul pastel. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class PastelCity : public smmg::Application {
public:
    PastelCity() : Application({.title = "Proiect 15 - Orasul pastel"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        ground.emplace(smmg::geometry::Grid(800.0f, 800.0f, 1, 1));
        // TODO (cerinta 1): strazile (de exemplu o bucla smmg::Spline + smmg::geometry::Ribbon), casele, palmierii, plaja.
        // TODO (cerinta 2): masina decapotabila, cu rotile separate (se rotesc si vireaza).
        camera.SetPosition({0.0f, 20.0f, 60.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        camera.farPlane = 3000.0f;
        controller.moveSpeed = 20.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 3): conducerea masinii (W/S, A/D) si camera care o urmareste.
        controller.Update(GetInput(), dt);
        cycle.Update(dt);
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        scene->Begin(camera, AspectRatio(), sky, 0.0018f);
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.6f, 0.88f, 0.55f, 1.0f}, .specular = 0.0f});
    }

    void OnGui() override
    {
        ImGui::Begin("Orasul pastel");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    PastelCity app;
    return app.Run();
}
