// Proiect 14 - Tancodrom. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class TankRange : public smmg::Application {
public:
    TankRange() : Application({.title = "Proiect 14 - Tancodrom"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // TODO (cerinta 1): terenul (procedural, ca la laboratorul 11, sau un decupaj SRTM din resources/geo),
        // ca smmg::geo::HeightField, ca sa puteti afla inaltimea si normala oriunde (HeightAt, NormalAt).
        ground.emplace(smmg::geometry::Grid(2000.0f, 2000.0f, 1, 1));
        // TODO (cerinta 2): cel putin 3 tancuri cu turela si teava articulate (graf de scena, laboratorul 7),
        // care se inclina dupa teren.
        tank.emplace(smmg::geometry::Box(3.4f, 2.0f, 7.0f));
        // TODO (cerinta 3): elicopterul cu rotor animat.

        camera.SetPosition({0.0f, 15.0f, -30.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        camera.farPlane = 8000.0f;
        controller.moveSpeed = 20.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        cycle.Update(dt);
        clouds.Update(dt);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.0007f);
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.4f, 0.48f, 0.22f, 1.0f}, .specular = 0.0f});
        scene->Draw(*tank, glm::translate(glm::mat4(1.0f), {0.0f, 1.0f, 0.0f}), {.color = {0.35f, 0.42f, 0.25f, 1}});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        clouds.Draw(camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), camera.Position(), cycle.State());
    }

    void OnGui() override
    {
        ImGui::Begin("Tancodrom");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground, tank;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::fx::CloudLayer clouds{70, 6000.0f, 1200.0f};
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    TankRange app;
    return app.Run();
}
