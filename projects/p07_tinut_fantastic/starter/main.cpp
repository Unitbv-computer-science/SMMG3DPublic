// Proiect 7 - Tinutul fantastic. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class Fantasy : public smmg::Application {
public:
    Fantasy() : Application({.title = "Proiect 7 - Tinutul fantastic"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // TODO (cerinta 1): terenul cu doua biomuri, de exemplu din smmg::PerlinNoise (Fbm), cu culori diferite.
        field.columns = field.rows = 257;
        field.cellSize = 8.0f;
        field.heights.assign(257 * 257, 0.0f);
        const smmg::PerlinNoise noise(21);
        for (int r = 0; r < field.rows; ++r) {
            for (int c = 0; c < field.columns; ++c) {
                const glm::vec2 p = field.SamplePosition(c, r);
                field.Ref(c, r) = static_cast<float>(noise.Fbm(p.x * 0.002, p.y * 0.002, 5)) * 80.0f;
            }
        }
        terrain.emplace(smmg::geometry::Terrain(field));
        // TODO (cerinta 2): cel putin 5 modele diferite, asezate pe teren.
        // TODO (cerinta 3): raul de lava animat (o panglica, smmg::geometry::Ribbon, cu un shader propriu).

        camera.SetPosition({-700.0f, 140.0f, 600.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        camera.farPlane = 8000.0f;
        controller.moveSpeed = 60.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        cycle.Update(dt);
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        scene->Begin(camera, AspectRatio(), sky, 0.0006f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.35f, 0.5f, 0.2f, 1.0f}, .specular = 0.0f});
        // TODO (cerinta 4): cerul cu ciclu zi-noapte (cycle.speed) si nori (smmg::fx::CloudLayer).
    }

    void OnGui() override
    {
        ImGui::Begin("Tinutul fantastic");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    smmg::geo::HeightField field;
    std::optional<smmg::Mesh> terrain;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Fantasy app;
    return app.Run();
}
