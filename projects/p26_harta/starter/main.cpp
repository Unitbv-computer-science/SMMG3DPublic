// Proiect 26 - Harta dinamica. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).
// Modulul hartii trebuie sa poata fi luat ca atare in alt proiect: puneti-l in fisiere separate (de exemplu
// Harta.h / Harta.cpp si shaderele lui), fara dependente de scena de mai jos. Toate fisierele .cpp si .h din acest
// folder se compileaza automat.

#include <smmg/smmg.h>

#include <cmath>
#include <optional>
#include <string>
#include <vector>

class DynamicMap : public smmg::Application {
public:
    DynamicMap() : Application({.title = "Proiect 26 - Harta dinamica"}) {}

private:
    struct Npc {
        std::string name;
        glm::vec3 position;
        float heading;
    };

    void OnInit() override
    {
        scene.emplace();
        ground.emplace(smmg::geometry::Grid(640.0f, 640.0f, 1, 1));
        house.emplace(smmg::paths::Resource("models/oras/building-small-a.glb"));
        traveller.emplace(smmg::paths::Resource("models/sat/calator.obj"));
        villager.emplace(smmg::paths::Resource("models/sat/hangiu.obj"));
        // Casele satului, in jurul pietei; alte modele: resources/models/oras si resources/models/sat.
        for (int i = 0; i < 6; ++i) {
            const float a = i * 1.047f;
            houses.push_back({std::cos(a) * 25.0f, 0.0f, std::sin(a) * 25.0f});
        }
        npcs = {{"Hangiul", {-6.0f, 0.0f, 4.0f}, 0.5f}, {"Fierarul", {8.0f, 0.0f, -6.0f}, 2.0f}};

        // TODO (cerinta 5): iconitele configurabile (forma, culoarea, marimea) pentru jucator, personaje, sarcini
        // si locatii. TODO (cerinta 6): sarcinile si locatiile, ale caror iconite apar si dispar in timpul jocului.

        birds.emplace(audio, smmg::paths::Resource("sounds/pasari.ogg"), smmg::audio::SoundOptions{.loop = true, .volume = 0.3f});
        birds->Play();
        cycle.hours = 15.0f;
        cycle.Recompute();
        camera.farPlane = 3000.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // Jucatorul: W A S D, camera la persoana a treia in spatele lui.
        const auto& in = GetInput();
        const float turn = (in.IsKeyDown(GLFW_KEY_A) ? 1.0f : 0.0f) - (in.IsKeyDown(GLFW_KEY_D) ? 1.0f : 0.0f);
        const float walk = (in.IsKeyDown(GLFW_KEY_W) ? 1.0f : 0.0f) - (in.IsKeyDown(GLFW_KEY_S) ? 1.0f : 0.0f);
        heading += turn * 2.0f * dt;
        const glm::vec3 forward(std::sin(heading), 0.0f, std::cos(heading));
        player += forward * walk * 5.0f * dt;
        camera.SetPosition(player - forward * 9.0f + glm::vec3(0.0f, 4.5f, 0.0f));
        camera.LookAt(player + glm::vec3(0.0f, 1.6f, 0.0f));
        audio.SetListener(camera.Position(), camera.Forward());
        // TODO (cerinta 10): fog of war: zonele prin care a trecut jucatorul devin treptat vizibile pe harta.
        // TODO (cerinta 8): obiectivul ales: distanta si directia pana la el.
        (void)dt;
    }

    void DrawWorld()
    {
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.3f, 0.48f, 0.2f, 1.0f}, .specular = 0.02f});
        for (const glm::vec3& h : houses) {
            scene->Draw(*house, glm::translate(glm::mat4(1.0f), h) * glm::scale(glm::mat4(1.0f), glm::vec3(4.0f)));
        }
        for (const Npc& n : npcs) {
            scene->Draw(*villager, glm::translate(glm::mat4(1.0f), n.position) * glm::rotate(glm::mat4(1.0f), n.heading, glm::vec3(0, 1, 0)));
        }
        scene->Draw(*traveller, glm::translate(glm::mat4(1.0f), player) * glm::rotate(glm::mat4(1.0f), heading, glm::vec3(0, 1, 0)));
    }

    void OnRender() override
    {
        // TODO (cerinta 1): randarea hartii: scena vazuta de sus (proiectie ortografica) intr-un gl::Framebuffer,
        // actualizata cand se misca jucatorul. TODO (cerinta 3): harta rotita dupa jucator sau cu nordul sus.
        const auto& sky = cycle.State();
        glClearColor(sky.fogColor.r, sky.fogColor.g, sky.fogColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(camera, AspectRatio(), sky, 0.002f);
        DrawWorld();
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        clouds.Draw(camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), camera.Position(), sky);
        // Cerintele comune: umbre (shadow mapping), texturi.
    }

    void OnGui() override
    {
        // TODO (cerinta 2): simbolul jucatorului (cu orientarea lui) pe harta; harta urmareste jucatorul sau un NPC.
        // TODO (cerinta 4): zoom din slider si din rotita mouse-ului, cu limite. TODO (cerinta 7): filtrul de distanta.
        // TODO (cerinta 9): iconitele de la marginea hartii dispar treptat.
        // TODO (cerinta 11): interfata: zoom, harta vizibila, mini / tot ecranul, orientarea, taste configurabile.
        ImGui::Begin("Harta");
        ImGui::Text("Jucatorul: %.0f, %.0f", player.x, player.z);
        ImGui::End();
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground;
    std::optional<smmg::Model> house, traveller, villager;
    std::vector<glm::vec3> houses;
    std::vector<Npc> npcs;
    glm::vec3 player{0.0f, 0.0f, 10.0f};
    float heading = 3.1416f;
    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> birds;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::fx::CloudLayer clouds{80, 4000.0f, 500.0f};
    smmg::Camera camera;
};

int main()
{
    DynamicMap app;
    return app.Run();
}
