// Proiect 13 - Relief Bran - Fundata din SRTM. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class BranFundata : public smmg::Application {
public:
    BranFundata() : Application({.title = "Proiect 13 - Bran - Fundata"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        tile = geo::LoadSrtm(smmg::paths::Resource("geo/bran_fundata.r16"));
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));
        // TODO (cerinta 1): shader propriu pentru teren, cu culoarea si textura alese dupa altitudine si panta
        // (pajiste, padure, stanca, zapada), ca la laboratorul 11.

        // Castelul Bran: 45.5149 N, 25.3672 E.
        const glm::vec2 b = geo::GeoToLocal(45.5149, 25.3672, tile.bounds);
        castlePos = {b.x, field.HeightAt(b.x, b.y), b.y};
        // TODO (cerinta 3): castelul simplificat (corpuri, turnuri, acoperisuri) pe pozitia reala.
        castle.emplace(smmg::geometry::Box(30.0f, 20.0f, 30.0f));

        camera.SetPosition(castlePos + glm::vec3(250.0f, 120.0f, 300.0f));
        camera.LookAt(castlePos);
        camera.nearPlane = 0.5f;
        camera.farPlane = 40000.0f;
        controller.moveSpeed = 120.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 2): coliziunea camerei cu terenul.
        cycle.Update(dt);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.00005f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.4f, 0.55f, 0.3f, 1.0f}, .specular = 0.0f});
        scene->Draw(*castle, glm::translate(glm::mat4(1.0f), castlePos + glm::vec3(0, 10, 0)), {.color = {0.9f, 0.9f, 0.85f, 1}});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    std::optional<smmg::fx::SceneShader> scene;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain, castle;
    glm::vec3 castlePos{0.0f};
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    BranFundata app;
    return app.Run();
}
