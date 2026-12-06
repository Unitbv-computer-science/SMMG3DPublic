// Proiect 21 - Misiuni de drone. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>
#include <vector>

class Drones : public smmg::Application {
public:
    Drones() : Application({.title = "Proiect 21 - Misiuni de drone"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // Teren cu dealuri din zgomot Perlin, 1 km x 1 km.
        smmg::PerlinNoise noise(21);
        field.columns = field.rows = 129;
        field.cellSize = 8.0f;
        field.heights.resize(field.columns * field.rows);
        for (int r = 0; r < field.rows; ++r) {
            for (int c = 0; c < field.columns; ++c) {
                const glm::vec2 p = field.SamplePosition(c, r);
                field.Ref(c, r) = std::max(0.0f, (static_cast<float>(noise.Fbm(p.x / 260.0, p.y / 260.0, 5)) - 0.45f) * 150.0f);
            }
        }
        terrain.emplace(smmg::geometry::Terrain(field));

        // Modelele din resources/models/drona (generate cu tools/make_drones.py): drona si elicea ei, pasarea si
        // aripa ei. Au fata spre +Z.
        drone.emplace(smmg::paths::Resource("models/drona/drona.obj"));
        bird.emplace(smmg::paths::Resource("models/drona/pasare.obj"));
        house.emplace(smmg::paths::Resource("models/oras/building-small-a.glb"));

        // TODO (cerinta 1): un grup de cel putin 15 drone care zboara sincronizat si pastreaza distanta intre ele;
        // fiecare drona are camera ei (video feed), aratata in panoul de control (randare intr-un gl::Framebuffer).
        for (int i = 0; i < 15; ++i) {
            drones.push_back({(i % 5 - 2) * 6.0f, 40.0f, (i / 5 - 1) * 6.0f});
        }

        buzz.emplace(audio, smmg::paths::Resource("sounds/zumzet.ogg"),
                     smmg::audio::SoundOptions{.loop = true, .spatial = true, .volume = 0.6f, .maxDistance = 100.0f});
        buzz->SetPitch(1.6f);
        buzz->Play();

        cycle.hours = 13.0f;
        cycle.Recompute();
        camera.SetPosition({0.0f, 70.0f, 80.0f});
        camera.LookAt({0.0f, 35.0f, 0.0f});
        camera.farPlane = 3000.0f;
        controller.moveSpeed = 25.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 2): misiuni: traseul se deseneaza pe teren cu mouse-ul (field.Raycast), apoi Start.
        // TODO (cerinta 3): formatiile linie, V, cerc si grid, cu trecere treptata; refacerea formatiei cand o
        // drona lipseste.
        // TODO (cerinta 4): ocolirea cladirilor si copacilor, inaltimea minima deasupra dealurilor, doborarea la coliziune.
        // TODO (cerinta 5): pasari care trebuie evitate si vant care schimba viteza dronelor.
        t += dt;
        for (glm::vec3& d : drones) {
            d.y = 40.0f + 0.5f * std::sin(t * 2.0f + d.x);
        }
        audio.SetListener(camera.Position(), camera.Forward());
        buzz->SetPosition(drones[7]);
        cycle.Update(dt);
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        glClearColor(sky.fogColor.r, sky.fogColor.g, sky.fogColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(camera, AspectRatio(), sky, 0.001f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.4f, 0.6f, 0.3f, 1.0f}, .specular = 0.0f});
        scene->Draw(*house, glm::translate(glm::mat4(1.0f), {30.0f, field.HeightAt(30.0f, -40.0f), -40.0f}) *
                                glm::scale(glm::mat4(1.0f), glm::vec3(16.0f)));
        for (const glm::vec3& d : drones) {
            scene->Draw(*drone, glm::translate(glm::mat4(1.0f), d) * glm::scale(glm::mat4(1.0f), glm::vec3(1.8f)));
        }
        scene->Draw(*bird, glm::translate(glm::mat4(1.0f), {20.0f * std::cos(t * 0.3f), 55.0f, 20.0f * std::sin(t * 0.3f)}) *
                               glm::scale(glm::mat4(1.0f), glm::vec3(1.6f)));
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        // Cerintele comune: umbre (shadow mapping), nori (fx::CloudLayer).
    }

    void OnGui() override
    {
        // TODO (cerinta 6): panoul de control: misiune noua, start, formatii, traseu vizibil sau ascuns si bordul
        // cu fiecare drona (activa sau nu, viteza, video feed).
        ImGui::Begin("Control misiune");
        ImGui::Text("%zu drone", drones.size());
        ImGui::End();
    }

    smmg::geo::HeightField field;
    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> terrain;
    std::optional<smmg::Model> drone, bird, house;
    std::vector<glm::vec3> drones;
    float t = 0.0f;
    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> buzz;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Drones app;
    return app.Run();
}
