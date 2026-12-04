// Proiect 3 - Submarin. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class Submarine : public smmg::Application {
public:
    Submarine() : Application({.title = "Proiect 3 - Submarin"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // TODO (cerinta 1): ocean cu valuri (shader propriu, ca la laboratorul 12), care urmareste camera.
        sea.emplace(smmg::geometry::Grid(4000.0f, 4000.0f, 1, 1));
        // TODO (cerinta 2): submarinul din piese (geometry::Lathe pentru corp) si elicea, care se roteste.
        sub.emplace(smmg::geometry::Box(7.0f, 7.0f, 60.0f));

        camera.SetPosition({0.0f, 20.0f, -70.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        camera.farPlane = 6000.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 3): motor, carma, scufundare si ridicare la suprafata.
        (void)dt;
        cycle.Update(dt);
        clouds.Update(dt);
    }

    void OnRender() override
    {
        // TODO (cerinta 4): sub apa ceata albastra, iar lumina scade cu adancimea.
        scene->Begin(camera, AspectRatio(), cycle.State(), 0.0002f);
        scene->Draw(*sub, glm::mat4(1.0f), {.color = {0.2f, 0.2f, 0.22f, 1.0f}});
        scene->Draw(*sea, glm::mat4(1.0f), {.color = {0.05f, 0.25f, 0.4f, 1.0f}, .specular = 0.8f});
        skyRenderer.Draw(cycle.State(), camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        clouds.Draw(camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), camera.Position(), cycle.State());
    }

    void OnGui() override
    {
        ImGui::Begin("Submarin");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> sea, sub;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::fx::CloudLayer clouds{60, 8000.0f, 1500.0f};
    smmg::Camera camera;
};

int main()
{
    Submarine app;
    return app.Run();
}
