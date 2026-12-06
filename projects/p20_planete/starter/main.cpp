// Proiect 20 - Generator de planete. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>
#include <random>

class Planets : public smmg::Application {
public:
    Planets() : Application({.title = "Proiect 20 - Generator de planete"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        Generate(seed);
        // Un model din fisier pe suprafata (nava de aterizare): resources/models/satelit.
        lander.emplace(smmg::paths::Resource("models/satelit/satelit.obj"));

        music.emplace(audio, smmg::paths::Resource("sounds/muzica_ambient.ogg"),
                      smmg::audio::SoundOptions{.loop = true, .stream = true, .volume = 0.3f});
        music->Play();
        glEnable(GL_DEPTH_TEST);
    }

    // TODO (cerinta 1): planeta generata determinist dintr-un seed (acelasi seed = aceeasi planeta).
    // TODO (cerinta 2): o sfera deformata cu munti, vai si campii (de exemplu un cub proiectat pe sfera, cu
    // zgomot Perlin 3D), cu o topologie optimizata. Aici este o sfera cu relief simplu, de 64 x 32 de segmente.
    void Generate(int newSeed)
    {
        seed = newSeed;
        smmg::PerlinNoise noise(static_cast<std::uint32_t>(seed));
        auto data = smmg::geometry::Sphere(radius, 128, 64);
        for (auto& v : data.vertices) {
            const glm::vec3 d = glm::normalize(v.position);
            const float h = 2.0f * static_cast<float>(noise.Noise(d.x * 3.0, d.y * 3.0, d.z * 3.0)) - 1.0f; // Noise: [0, 1]
            v.position = d * (radius + std::max(0.0f, h) * 250.0f);
            // TODO (cerinta 3): biomurile (padure, campie, ocean, desert, jungla, tundra) dupa altitudine,
            // latitudine si umiditate. Aici: albastru sub nivelul marii, verde deasupra.
            v.color = h < 0.0f ? glm::vec4(0.1f, 0.3f, 0.6f, 1.0f) : glm::vec4(0.35f, 0.55f, 0.25f, 1.0f);
        }
        data.ComputeNormals();
        planet.emplace(data);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 4): rotirea planetei cu mouse-ul, aterizarea si mersul pe suprafata; incarcarea dinamica
        // a zonelor din jurul exploratorului.
        const auto& in = GetInput();
        if (in.IsMouseDown(GLFW_MOUSE_BUTTON_LEFT) && !in.GuiWantsMouse()) {
            yaw -= in.MouseDelta().x * 0.005f;
            pitch = glm::clamp(pitch + in.MouseDelta().y * 0.005f, -1.4f, 1.4f);
        }
        distance = glm::clamp(distance * (1.0f - 0.1f * in.ScrollDelta().y), radius * 1.1f, radius * 6.0f);
        yaw += 0.03f * dt;
    }

    void OnRender() override
    {
        const glm::vec3 eye = distance * glm::vec3(std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw));
        const glm::mat4 view = glm::lookAt(eye, glm::vec3(0.0f), glm::vec3(0, 1, 0));
        const glm::mat4 proj = glm::perspective(glm::radians(55.0f), AspectRatio(), 50.0f, 60000.0f);
        smmg::fx::SkyState space;
        space.zenithColor = space.horizonColor = glm::vec3(0.0f);
        space.starVisibility = 1.0f;
        space.lightDirection = glm::normalize(glm::vec3(0.9f, 0.3f, 0.3f));
        space.ambient = glm::vec3(0.05f);
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(view, proj, eye, space, 0.0f);
        scene->Draw(*planet, glm::mat4(1.0f), {.specular = 0.1f});
        const glm::vec3 top(0.0f, radius + 260.0f, 0.0f);
        scene->Draw(*lander, glm::translate(glm::mat4(1.0f), top) * glm::scale(glm::mat4(1.0f), glm::vec3(40.0f)));
        sky.Draw(space, view, proj, static_cast<float>(Time()));
        // Cerintele comune: umbre (shadow mapping), cer cu nori si soare la suprafata (fx::CloudLayer).
    }

    void OnGui() override
    {
        // TODO (cerinta 5): panoul cu butonul de generare, seed-ul si informatiile despre planeta.
        ImGui::Begin("Planeta");
        ImGui::InputInt("Seed", &seedInput);
        if (ImGui::Button("Genereaza")) {
            Generate(seedInput);
        }
        ImGui::SameLine();
        if (ImGui::Button("Planeta noua")) {
            seedInput = static_cast<int>(std::random_device{}() % 100000u);
            Generate(seedInput);
        }
        ImGui::Text("Seed: %d", seed);
        // TODO (cerinta 6): 60 FPS (nivel de detaliu dupa distanta, pooling, memorie), generare in cel mult 10 s.
        ImGui::Text("%.0f FPS", ImGui::GetIO().Framerate);
        ImGui::End();
    }

    const float radius = 3000.0f;
    int seed = 2027, seedInput = 2027;
    float yaw = 0.0f, pitch = 0.3f, distance = 9000.0f;
    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> planet;
    std::optional<smmg::Model> lander;
    smmg::fx::SkyRenderer sky;
    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> music;
};

int main()
{
    Planets app;
    return app.Run();
}
