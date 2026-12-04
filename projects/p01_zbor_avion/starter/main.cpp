// Proiect 1 - Zbor cu avionul, aeroportul Brasov-Ghimbav. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class Flight : public smmg::Application {
public:
    Flight() : Application({.title = "Proiect 1 - Zbor, aeroportul Brasov-Ghimbav"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        const auto full = geo::LoadSrtm(smmg::paths::Resource("geo/brasov.r16"));
        tile = geo::Crop(full, {45.600, 25.380, 45.800, 25.700});
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));

        // Aeroportul Brasov-Ghimbav: aproximativ 45.7035 N, 25.5245 E, pista de 2800 x 45 m, directia ~ 030 grade.
        const glm::vec2 a = geo::GeoToLocal(45.7035, 25.5245, tile.bounds);
        airport = {a.x, field.HeightAt(a.x, a.y), a.y};
        // TODO (cerinta 1): pista (terenul nivelat sub ea), turnul de control si 2 hangare.
        // TODO (cerinta 2): avionul din piese (geometry::Lathe pentru fuselaj), cu elice care se roteste.
        plane.emplace(smmg::geometry::Box(10.0f, 1.0f, 8.0f));

        camera.SetPosition(airport + glm::vec3(0.0f, 30.0f, 60.0f));
        camera.LookAt(airport);
        camera.nearPlane = 0.3f;
        camera.farPlane = 40000.0f;
        controller.moveSpeed = 100.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 3): zbor simplificat (viteza, tangaj, ruliu, girare), decolare si aterizare.
        // TODO (cerinta 4): camera in cockpit si camera din exterior.
        controller.Update(GetInput(), dt);
        cycle.Update(dt);
        clouds.Update(dt);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.0001f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.45f, 0.6f, 0.35f, 1.0f}, .specular = 0.0f});
        scene->Draw(*plane, glm::translate(glm::mat4(1.0f), airport + glm::vec3(0.0f, 2.0f, 0.0f)), {.color = {1, 1, 1, 1}});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        clouds.Draw(camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), camera.Position(), cycle.State());
    }

    void OnGui() override
    {
        ImGui::Begin("Zbor");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain, plane;
    glm::vec3 airport{0.0f};
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::fx::CloudLayer clouds{120, 30000.0f, 2200.0f};
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Flight app;
    return app.Run();
}
