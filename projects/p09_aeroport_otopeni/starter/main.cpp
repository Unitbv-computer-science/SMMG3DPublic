// Proiect 9 - Aeroportul Otopeni. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class Otopeni : public smmg::Application {
public:
    Otopeni() : Application({.title = "Proiect 9 - Aeroportul Otopeni"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        const auto full = geo::LoadSrtm(smmg::paths::Resource("geo/bucuresti.r16"));
        tile = geo::Crop(full, {44.520, 26.000, 44.620, 26.180});
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));
        // Aeroportul: aproximativ 44.5713 N, 26.0850 E; doua piste paralele de 3500 x 45 m, directia 082 / 262.
        const glm::vec2 a = geo::GeoToLocal(44.5713, 26.0850, tile.bounds);
        airport = {a.x, field.HeightAt(a.x, a.y), a.y};
        // TODO (cerinta 1): pistele si caile de rulare cu marcaje (dreptunghiuri subtiri pe teren).
        // TODO (cerinta 2): turnul de control, hangarele, terminalul.
        // TODO (cerinta 3): avionul si traseul pe care ruleaza (smmg::Spline).

        camera.SetPosition(airport + glm::vec3(0.0f, 150.0f, 900.0f));
        camera.LookAt(airport);
        camera.nearPlane = 0.5f;
        camera.farPlane = 30000.0f;
        controller.moveSpeed = 150.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 4): camera libera si camera din turn.
        controller.Update(GetInput(), dt);
        cycle.Update(dt);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.0001f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.45f, 0.55f, 0.3f, 1.0f}, .specular = 0.0f});
        // TODO (cerinta 5): lumini de pista noaptea (smmg::fx::BillboardBatch, BlendMode::Additive).
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        ImGui::Begin("Otopeni");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain;
    glm::vec3 airport{0.0f};
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Otopeni app;
    return app.Run();
}
