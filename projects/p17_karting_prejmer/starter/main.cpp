// Proiect 17 - Karting la Prejmer. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class Karting : public smmg::Application {
public:
    Karting() : Application({.title = "Proiect 17 - Karting la Prejmer"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // Zona Prejmer, decupata din placa brasov. Imaginea satelitara brasov_sat.jpg acopera toata placa:
        // coordonatele de textura ale decupajului trebuie recalculate (vezi resources/geo/README.md).
        const auto full = geo::LoadSrtm(smmg::paths::Resource("geo/brasov.r16"));
        tile = geo::Crop(full, {45.700, 25.740, 45.745, 25.800});
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));

        // TODO (cerinta 1): traseul pistei (smmg::Spline inchis) si mesh-ul ei (geometry::Ribbon), pe teren.
        // TODO (cerinta 2): kart-ul din piese (cutii, cilindri), cu roti care se rotesc si roti din fata care vireaza.
        kart.emplace(smmg::geometry::Box(1.1f, 0.4f, 1.9f));

        const glm::vec2 p = geo::GeoToLocal(45.7215, 25.7700, tile.bounds);
        kartPosition = {p.x, field.HeightAt(p.x, p.y), p.y};
        camera.nearPlane = 0.05f;
        camera.farPlane = 8000.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 3): fizica simplificata: W/S acceleratie si frana, A/D viraj, frecare.
        (void)dt;
        // TODO (cerinta 4): camera in kart si camera din exterior (tasta C).
        camera.SetPosition(kartPosition + glm::vec3(0.0f, 3.0f, 7.0f));
        camera.LookAt(kartPosition);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State());
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.4f, 0.6f, 0.3f, 1.0f}, .specular = 0.0f});
        scene->Draw(*kart, glm::translate(glm::mat4(1.0f), kartPosition + glm::vec3(0, 0.2f, 0)),
                    {.color = {0.9f, 0.15f, 0.1f, 1.0f}});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        // TODO (cerinta 5): bordul: viteza (smmg::hud::Gauge), turul si cronometrul.
    }

    std::optional<smmg::fx::SceneShader> scene;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain, kart;
    glm::vec3 kartPosition{0.0f};
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
};

int main()
{
    Karting app;
    return app.Run();
}
