// Proiect 2 - Relief SRTM colorat dupa altitudine. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

namespace geo = smmg::geo;

class Relief : public smmg::Application {
public:
    Relief() : Application({.title = "Proiect 2 - Relief SRTM"}) {}

private:
    void OnInit() override
    {
        shader.emplace(smmg::paths::Lab("shaders/relief.vert"), smmg::paths::Lab("shaders/relief.frag"));

        // TODO (cerinta 1): incarcati si un fisier .hgt intreg (de exemplu N45E025.hgt), nu doar decupajul.
        tile = geo::LoadSrtm(smmg::paths::Resource("geo/brasov.r16"));
        field = geo::ToHeightField(tile);
        mesh.emplace(smmg::geometry::Terrain(field));

        camera.SetPosition({0.0f, field.MaxHeight() + 1000.0f, 15000.0f});
        camera.LookAt({0.0f, field.MinHeight(), 0.0f});
        camera.nearPlane = 2.0f;
        camera.farPlane = 120000.0f;
        controller.moveSpeed = 400.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 4): camera nu coboara niciodata sub teren (field.HeightAt). Mod de mers si mod de zbor.
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        shader->Use();
        shader->Set("uView", camera.ViewMatrix());
        shader->Set("uProjection", camera.ProjectionMatrix(AspectRatio()));
        shader->Set("uLightDir", sky.lightDirection);
        shader->Set("uLightColor", sky.lightColor);
        shader->Set("uAmbient", sky.ambient);
        mesh->Draw();
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        ImGui::Begin("Relief");
        ImGui::Text("Teren %d x %d, %.0f m - %.0f m", field.columns, field.rows, field.MinHeight(), field.MaxHeight());
        // TODO (cerinta 3): pragurile si culorile gradientului, reglabile.
        ImGui::End();
    }

    std::optional<smmg::gl::Shader> shader;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> mesh;

    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Relief app;
    return app.Run();
}
