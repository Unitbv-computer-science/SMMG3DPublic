// Proiect 22 - Depozit inteligent. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <format>
#include <optional>
#include <vector>

class Warehouse : public smmg::Application {
public:
    Warehouse() : Application({.title = "Proiect 22 - Depozit inteligent"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        floor.emplace(smmg::geometry::Grid(40.0f, 30.0f, 1, 1));

        // Modelele din resources/models/depozit (generate cu tools/make_warehouse.py): raft 2,7 x 3 x 1,1 m,
        // robot cu fata spre +Z, cutie, palet si banda transportoare.
        rack.emplace(smmg::paths::Resource("models/depozit/raft.obj"));
        robot.emplace(smmg::paths::Resource("models/depozit/robot.obj"));
        box.emplace(smmg::paths::Resource("models/depozit/cutie.obj"));

        // TODO (cerinta 1): planul depozitului ca grid sau graf: cel putin 50 de rafturi, 2 statii de primire,
        // 2 statii de expediere si culoarele dintre ele. Aici este un singur rand de 6 rafturi.
        for (int i = 0; i < 6; ++i) {
            racks.push_back({-7.5f + 3.0f * i, 0.0f, -2.0f});
        }
        // TODO (cerinta 2): inventarul (id, nume, cantitate, locatie), cu adaugare si stergere de produse.
        // TODO (cerinta 3): cel putin 5 roboti care primesc sarcini, ridica si aseaza produsele.

        hum.emplace(audio, smmg::paths::Resource("sounds/zumzet.ogg"), smmg::audio::SoundOptions{.loop = true, .volume = 0.3f});
        hum->Play();

        camera.SetPosition({0.0f, 6.0f, 12.0f});
        camera.LookAt({0.0f, 0.5f, 0.0f});
        controller.moveSpeed = 6.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        const float step = sim.Delta(dt);
        // TODO (cerinta 4): navigarea cu A*, Dijkstra, BFS sau un grid de navigare.
        // TODO (cerinta 5): comenzile genereaza sarcini; planificatorul le da robotilor (cel mai apropiat robot,
        // primul liber, coada de prioritati sau cea mai scurta finalizare).
        // TODO (cerinta 6): evitarea coliziunilor (rezervarea celulelor, asteptare, replanificare).
        // Robotul de proba merge pe culoar, dus-intors.
        robotX += direction * 1.5f * step;
        if (std::abs(robotX) > 8.0f) {
            direction = -direction;
            robotX = glm::clamp(robotX, -8.0f, 8.0f);
        }
        audio.SetListener(camera.Position(), camera.Forward());
    }

    void OnRender() override
    {
        // Hala este inchisa: lumina vine de la lampile din tavan. Aici e o singura lumina directionala; pentru lampi
        // si umbre scrieti propriul shader (laboratoarele 6 si 8).
        smmg::fx::SkyState light;
        light.lightDirection = glm::normalize(glm::vec3(0.3f, 1.0f, 0.4f));
        light.lightColor = glm::vec3(0.8f);
        light.ambient = glm::vec3(0.25f);
        glClearColor(0.08f, 0.08f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(camera, AspectRatio(), light, 0.0f);
        scene->Draw(*floor, glm::mat4(1.0f), {.color = {0.6f, 0.6f, 0.62f, 1.0f}, .specular = 0.1f});
        for (const glm::vec3& p : racks) {
            scene->Draw(*rack, glm::translate(glm::mat4(1.0f), p));
            scene->Draw(*box, glm::translate(glm::mat4(1.0f), p + glm::vec3(-0.6f, 0.84f, 0.0f)));
        }
        const float yaw = direction > 0 ? glm::half_pi<float>() : -glm::half_pi<float>();
        const glm::mat4 r = glm::rotate(glm::translate(glm::mat4(1.0f), {robotX, 0.0f, 0.0f}), yaw, glm::vec3(0, 1, 0));
        scene->Draw(*robot, r);
    }

    void OnGui() override
    {
        // TODO (cerinta 7): Start, Pauza, Reset si viteza simularii sunt deja in panou; Reset trebuie sa reporneasca
        // simularea. TODO (cerinta 8): statisticile reale si distanta parcursa de fiecare robot.
        if (smmg::ui::SimulationPanel("Depozit", sim,
                                      {{"Roboti activi", sim.running ? "1" : "0"},
                                       {"Comenzi terminate", "0"},
                                       {"Comenzi in asteptare", "0"},
                                       {"Timp mediu de livrare", "-"}}) == smmg::ui::SimulationAction::Reset) {
            robotX = 0.0f;
        }
        // TODO (cerinta 9): 10 roboti, 200 de produse si comenzi generate continuu, fara scaderi de FPS.
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> floor;
    std::optional<smmg::Model> rack, robot, box;
    std::vector<glm::vec3> racks;
    float robotX = 0.0f, direction = 1.0f;

    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> hum;
    smmg::ui::SimulationControls sim;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Warehouse app;
    return app.Run();
}
