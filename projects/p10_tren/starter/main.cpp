// Proiect 10 - Trenul Bucuresti - Brasov, tronsonul Predeal - Brasov. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class Train : public smmg::Application {
public:
    Train() : Application({.title = "Proiect 10 - Trenul Predeal - Brasov"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        const auto full = geo::LoadSrtm(smmg::paths::Resource("geo/brasov.r16"));
        tile = geo::Crop(full, {45.480, 25.540, 45.680, 25.670});
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));

        // Traseul: linia din geo/rail_predeal_brasov.geojson, adusa in coordonatele terenului.
        std::vector<glm::vec3> points;
        for (const auto& f : geo::LoadGeoJson(smmg::paths::Resource("geo/rail_predeal_brasov.geojson"))) {
            if (f.type == geo::GeoFeature::Type::Line) {
                for (const auto& p : f.parts[0]) {
                    const glm::vec2 q = geo::GeoToLocal(p.y, p.x, tile.bounds);
                    points.push_back({q.x, field.HeightAt(q.x, q.y) + 1.0f, q.y});
                }
            }
        }
        track = smmg::Spline(points);
        // TODO (cerinta 1): calea ferata: sine, traverse, terasament. Panta trebuie sa fie mica (netezire).
        // TODO (cerinta 2): locomotiva si vagoanele (din piese), fiecare asezat pe traseu.
        loco.emplace(smmg::geometry::Box(3.0f, 4.0f, 18.0f));

        camera.nearPlane = 0.1f;
        camera.farPlane = 20000.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 4): maneta de tractiune, frana, viteza.
        s = std::min(s + 15.0f * dt, track.Length());
        // TODO (cerinta 3): camera in cabina, in vagon si din exterior.
        const glm::vec3 p = track.PositionAt(s);
        camera.SetPosition(p + glm::vec3(40.0f, 25.0f, 40.0f));
        camera.LookAt(p);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.0001f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.45f, 0.6f, 0.35f, 1.0f}, .specular = 0.0f});
        scene->Draw(*loco, track.FrameAt(s) * glm::translate(glm::mat4(1.0f), {0.0f, 2.0f, 0.0f}),
                    {.color = {0.75f, 0.12f, 0.1f, 1.0f}});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        // TODO (cerinta 4): panoul mecanicului (smmg::hud::Gauge, smmg::hud::Bar).
    }

    std::optional<smmg::fx::SceneShader> scene;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain, loco;
    smmg::Spline track;
    float s = 0.0f;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
};

int main()
{
    Train app;
    return app.Run();
}
