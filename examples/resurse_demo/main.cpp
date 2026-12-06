// Resursele comune pentru proiecte: toate modelele din resources/models (incarcate cu Assimp, cu texturi),
// sunete din resources/sounds (ambianta, un motor 3D care se aude dupa pozitie) si panoul de simulare.
//
// Taste: click dreapta + mouse = privire, W A S D / Q E = deplasare, Spatiu = claxon (sunet 3D).

#include <smmg/smmg.h>

#include <algorithm>
#include <format>
#include <optional>
#include <vector>

namespace fx = smmg::fx;
using smmg::paths::Resource;

class ResurseDemo : public smmg::Application {
public:
    ResurseDemo() : Application({.title = "SMMG3D - resurse comune (modele, sunete)"}) {}

private:
    struct Item {
        std::string name;
        smmg::Model model;
        glm::mat4 transform;
    };

    void Add(const std::string& file, float size)
    {
        smmg::Model m(Resource("models/" + file));
        const glm::vec3 extent = m.BoundsMax() - m.BoundsMin();
        const float s = size / std::max({extent.x, extent.y, extent.z});
        const int i = static_cast<int>(items.size());
        const glm::vec3 slot(static_cast<float>(i % 8) * 6.0f - 21.0f, 0.0f, static_cast<float>(i / 8) * 7.0f - 10.0f);
        const glm::vec3 base(0.5f * (m.BoundsMin().x + m.BoundsMax().x), m.BoundsMin().y,
                             0.5f * (m.BoundsMin().z + m.BoundsMax().z));
        glm::mat4 t = glm::translate(glm::mat4(1.0f), slot) * glm::scale(glm::mat4(1.0f), glm::vec3(s)) *
                      glm::translate(glm::mat4(1.0f), -base);
        items.push_back({file, std::move(m), t});
    }

    void OnInit() override
    {
        shader.emplace();
        ground.emplace(smmg::geometry::Grid(80.0f, 60.0f, 1, 1));
        for (const char* f : {"oras/building-small-a.glb", "oras/building-small-b.glb", "oras/building-small-c.glb",
                              "oras/building-small-d.glb", "oras/building-garage.glb", "oras/grass-trees.glb",
                              "oras/grass-trees-tall.glb", "oras/pavement-fountain.glb"}) {
            Add(f, 4.5f);
        }
        for (const char* f : {"oras/road-straight-lightposts.glb", "oras/cloud.glb", "oras/flag.glb", "oras/grass.glb",
                              "oras/brick.glb", "vehicule/vehicle-truck-red.glb", "vehicule/vehicle-truck-green.glb",
                              "CesiumMilkTruck/CesiumMilkTruck.gltf"}) {
            Add(f, 3.5f);
        }
        for (const char* f : {"Lantern/Lantern.gltf", "AntiqueCamera/AntiqueCamera.gltf", "Corset/Corset.gltf",
                              "BoomBox/BoomBox.gltf", "WaterBottle/WaterBottle.gltf", "Avocado/Avocado.gltf",
                              "TrafficCone/TrafficCone.gltf", "BarramundiFish/BarramundiFish.gltf", "Fox/Fox.gltf",
                              "satelit/satelit.obj", "tank/hull.obj", "helicopter/body.obj"}) {
            Add(f, 3.0f);
        }
        truck.emplace(Resource("models/vehicule/vehicle-truck-yellow.glb"));

        music.emplace(audio, Resource("sounds/muzica_ambient.ogg"), smmg::audio::SoundOptions{.loop = true, .stream = true, .volume = 0.25f});
        engine.emplace(audio, Resource("sounds/motor.ogg"),
                       smmg::audio::SoundOptions{.loop = true, .spatial = true, .volume = 0.8f, .minDistance = 3.0f, .maxDistance = 80.0f});
        music->Play();

        cycle.hours = 15.0f;
        cycle.Recompute();
        camera.SetPosition({0.0f, 14.0f, 32.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        controller.moveSpeed = 12.0f;
        glEnable(GL_DEPTH_TEST);
        sim.running = true;
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        clouds.Update(dt);
        const float step = sim.Delta(dt);
        angle += 0.25f * step;
        if (step > 0.0f) {
            ++laps;
            engine->Play();
        } else {
            engine->Stop();
        }
        audio.SetListener(camera.Position(), camera.Forward());
        engine->SetPosition(TruckPosition());
        engine->SetPitch(0.7f + 0.15f * sim.speed);
        if (GetInput().WasKeyPressed(GLFW_KEY_SPACE)) {
            audio.PlayAt(Resource("sounds/clopot.ogg"), TruckPosition());
        }
    }

    glm::vec3 TruckPosition() const { return {26.0f * std::cos(angle), 0.0f, 22.0f * std::sin(angle)}; }

    void OnRender() override
    {
        const fx::SkyState& sky = cycle.State();
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());
        shader->Begin(view, projection, camera.Position(), sky, 0.0015f);
        shader->Draw(*ground, glm::mat4(1.0f), {.color = {0.45f, 0.6f, 0.35f, 1.0f}, .specular = 0.05f});
        for (const Item& it : items) {
            shader->Draw(it.model, it.transform);
        }
        const glm::vec3 p = TruckPosition();
        const glm::mat4 t = glm::rotate(glm::translate(glm::mat4(1.0f), p), -angle, glm::vec3(0, 1, 0)) *
                            glm::scale(glm::mat4(1.0f), glm::vec3(2.5f));
        shader->Draw(*truck, t);
        skyRenderer.Draw(sky, view, projection, static_cast<float>(Time()));
        clouds.Draw(view, projection, camera.Position(), sky);
    }

    void OnGui() override
    {
        const glm::mat4 vp = camera.ProjectionMatrix(AspectRatio()) * camera.ViewMatrix();
        for (const Item& it : items) {
            const glm::vec3 w = glm::vec3(it.transform[3]) + glm::vec3(0.0f, 0.3f, 2.2f);
            smmg::hud::Label(w, it.name, vp, IM_COL32(255, 255, 255, 220), glm::length(w - camera.Position()), 40.0f);
        }
        if (smmg::ui::SimulationPanel("Camionul", sim,
                                      {{"Modele incarcate", std::to_string(items.size() + 1)},
                                       {"Sunet", audio.Available() ? "da" : "indisponibil"},
                                       {"Unghi", std::format("{:.0f} grade", glm::degrees(angle))}}) ==
            smmg::ui::SimulationAction::Reset) {
            angle = 0.0f;
        }
    }

    std::optional<fx::SceneShader> shader;
    std::optional<smmg::Mesh> ground;
    std::vector<Item> items;
    std::optional<smmg::Model> truck;
    float angle = 0.0f;
    int laps = 0;

    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> music;
    std::optional<smmg::audio::Sound> engine;
    smmg::ui::SimulationControls sim;

    fx::DayNightCycle cycle;
    fx::SkyRenderer skyRenderer;
    fx::CloudLayer clouds{40, 600.0f, 60.0f};
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    ResurseDemo app;
    return app.Run();
}
