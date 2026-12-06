// Proiect 19 - Simulator de trafic. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <format>
#include <optional>
#include <vector>

class Traffic : public smmg::Application {
public:
    Traffic() : Application({.title = "Proiect 19 - Simulator de trafic"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        ground.emplace(smmg::geometry::Grid(600.0f, 600.0f, 1, 1));
        road.emplace(smmg::geometry::Box(8.0f, 0.1f, 1.0f));

        // TODO (cerinta 1): reteaua de drumuri ca graf: noduri (intersectii) si muchii (strazi), cel putin
        // 8 strazi si 4 intersectii, cu mai multe rute intre doua puncte. Aici sunt doar doua strazi care se
        // intersecteaza, desenate ca niste cutii plate.
        streets = {{{-100.0f, 0.0f, 0.0f}, {100.0f, 0.0f, 0.0f}}, {{0.0f, 0.0f, -100.0f}, {0.0f, 0.0f, 100.0f}}};

        // Un vehicul incarcat din fisier (resources/models/vehicule). Modelul are fata spre +Z.
        truck.emplace(smmg::paths::Resource("models/vehicule/vehicle-truck-red.glb"));
        // TODO (cerinta 2): vehicule autonome, fiecare cu o destinatie; la sosire primesc alta destinatie.
        // TODO (cerinta 3): ruta spre destinatie cu A*, Dijkstra sau BFS pe graful drumurilor.

        engine.emplace(audio, smmg::paths::Resource("sounds/motor.ogg"),
                       smmg::audio::SoundOptions{.loop = true, .spatial = true, .volume = 0.6f, .maxDistance = 80.0f});
        engine->Play();

        cycle.hours = 15.0f;
        cycle.Recompute();
        camera.SetPosition({-40.0f, 45.0f, 90.0f});
        camera.LookAt({0.0f, 0.0f, 0.0f});
        camera.farPlane = 3000.0f;
        controller.moveSpeed = 25.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        const float step = sim.Delta(dt); // 0 cand simularea e oprita, dt * viteza altfel
        // TODO (cerinta 4): regulile de trafic: banda din dreapta, oprire la rosu, prioritate de dreapta.
        // TODO (cerinta 5): semafoare automate in intersectii (verde, galben, rosu).
        // TODO (cerinta 6): franare si distanta de siguranta fata de vehiculul din fata, fara coliziuni.
        truckX += 8.0f * step;
        if (truckX > 100.0f) {
            truckX = -100.0f;
        }
        audio.SetListener(camera.Position(), camera.Forward());
        engine->SetPosition(TruckPosition());
    }

    glm::vec3 TruckPosition() const { return {truckX, 0.1f, 2.0f}; }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        scene->Begin(camera, AspectRatio(), sky, 0.001f);
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.35f, 0.55f, 0.3f, 1.0f}, .specular = 0.0f});
        for (const auto& [a, b] : streets) {
            const glm::vec3 d = b - a;
            const glm::mat4 m = glm::translate(glm::mat4(1.0f), 0.5f * (a + b) + glm::vec3(0, 0.05f, 0)) *
                                glm::rotate(glm::mat4(1.0f), std::atan2(d.x, d.z), glm::vec3(0, 1, 0)) *
                                glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 1.0f, glm::length(d)));
            scene->Draw(*road, m, {.color = {0.2f, 0.2f, 0.22f, 1.0f}, .specular = 0.1f});
        }
        // Camionul merge spre +X: rotit cu 90 de grade fata de +Z si scalat la ~4,4 m lungime.
        const glm::mat4 t = glm::translate(glm::mat4(1.0f), TruckPosition()) *
                            glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(0, 1, 0)) *
                            glm::scale(glm::mat4(1.0f), glm::vec3(1.55f)) * glm::translate(glm::mat4(1.0f), {0.0f, 0.3f, 0.0f});
        scene->Draw(*truck, t);
        // Cerintele comune: umbre (shadow mapping, laboratorul 8), nori (fx::CloudLayer), cladiri si copaci din
        // resources/models, sunet de ambianta.
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
    }

    void OnGui() override
    {
        // TODO (cerinta 7): Start, Pauza, Reset si viteza simularii sunt deja in panou; Reset trebuie sa reporneasca
        // simularea. TODO (cerinta 8): statisticile reale (curse, durata medie, asteptarea la intersectii).
        if (smmg::ui::SimulationPanel("Trafic", sim,
                                      {{"Vehicule", "1"},
                                       {"Curse terminate", "0"},
                                       {"Viteza medie", std::format("{:.1f} km/h", sim.running ? 28.8f : 0.0f)}}) ==
            smmg::ui::SimulationAction::Reset) {
            truckX = -100.0f;
        }
        // TODO (cerinta 9): 20 de vehicule la cel putin 60 FPS.
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground, road;
    std::optional<smmg::Model> truck;
    std::vector<std::pair<glm::vec3, glm::vec3>> streets;
    float truckX = -15.0f;

    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> engine;
    smmg::ui::SimulationControls sim;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Traffic app;
    return app.Run();
}
