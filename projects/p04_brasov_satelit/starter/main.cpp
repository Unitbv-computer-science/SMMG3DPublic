// Proiect 4 - Relief real Brasov cu textura satelitara. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class Brasov : public smmg::Application {
public:
    Brasov() : Application({.title = "Proiect 4 - Brasov, relief si imagine satelitara"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        tile = geo::LoadSrtm(smmg::paths::Resource("geo/tampa_postavaru.r16"));
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));
        // TODO (cerinta 2): imaginea geo/tampa_postavaru_sat.jpg drapata pe teren. Verificati ca Tampa si
        // Piata Sfatului ajung in locul potrivit (geo::GeoToLocal) si ca imaginea nu e intoarsa.

        camera.SetPosition({0.0f, field.MaxHeight() + 300.0f, 6000.0f});
        camera.LookAt({0.0f, field.MinHeight(), 0.0f});
        camera.nearPlane = 0.5f;
        camera.farPlane = 40000.0f;
        controller.moveSpeed = 150.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 3): coliziunea camerei cu terenul (mers pe jos si zbor).
        cycle.Update(dt);
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.00004f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.5f, 0.6f, 0.4f, 1.0f}, .specular = 0.0f});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        const glm::vec3 p = camera.Position();
        const glm::dvec2 ll = geo::LocalToGeo(p.x, p.z, tile.bounds);
        ImGui::Begin("Brasov");
        ImGui::Text("%.5f N  %.5f E  altitudine %.0f m", ll.x, ll.y, p.y);
        ImGui::End();
    }

    std::optional<smmg::fx::SceneShader> scene;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Brasov app;
    return app.Run();
}
