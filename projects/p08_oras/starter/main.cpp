// Proiect 8 - Oras: Piata Sfatului din Brasov sau Palatul Parlamentului din Bucuresti. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class City : public smmg::Application {
public:
    City() : Application({.title = "Proiect 8 - Oras"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        ground.emplace(smmg::geometry::Grid(400.0f, 400.0f, 1, 1));
        box.emplace(smmg::geometry::Box());
        // Constructii utile: geometry::Box, geometry::Extrude (prisma dupa un contur, de exemplu acoperisuri in
        // doua ape sau cladiri dupa un contur OpenStreetMap), geometry::Cone cu 4 laturi (acoperis piramidal).

        // TODO (cerinta 1): cladirea principala (Casa Sfatului / Palatul Parlamentului) si inca una (Biserica Neagra).
        // TODO (cerinta 2): casele din jurul pietei, cu fatade texturate (fotografii proprii sau texturi generate).

        camera.SetPosition({0.0f, 1.7f, 45.0f});
        camera.LookAt({0.0f, 8.0f, 0.0f});
        camera.nearPlane = 0.1f;
        controller.moveSpeed = 3.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 3): camera de pieton (inaltimea ochilor) care nu intra in cladiri
        // (smmg::Sphere, smmg::AABB, smmg::PushOut din smmg/scene/Collision.h).
        cycle.Update(dt);
    }

    void OnRender() override
    {
        // TODO (cerinta 4): noaptea, felinare care lumineaza strada (lumini punctiforme, laboratorul 6).
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.0015f);
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.55f, 0.53f, 0.5f, 1.0f}, .specular = 0.0f});
        scene->Draw(*box, glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, 5.5f, 0.0f}), {16.0f, 11.0f, 30.0f}),
                    {.color = {0.93f, 0.88f, 0.75f, 1.0f}});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        ImGui::Begin("Oras");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground, box;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    City app;
    return app.Run();
}
