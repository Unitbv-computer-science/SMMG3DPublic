// Proiect 25 - Sistem meteo. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).
// Modulul de vreme trebuie sa poata fi luat ca atare in alt proiect: puneti-l in fisiere separate (de exemplu
// Vreme.h / Vreme.cpp si shaderele lui), fara dependente de scena de mai jos. Toate fisierele .cpp si .h din
// acest folder se compileaza automat.

#include <smmg/smmg.h>

#include <optional>
#include <random>
#include <vector>

class Meteo : public smmg::Application {
public:
    Meteo() : Application({.title = "Proiect 25 - Sistem meteo"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // Peisajul: dealuri din zgomot Perlin, plat in jurul casei.
        smmg::PerlinNoise noise(5);
        field.columns = field.rows = 151;
        field.cellSize = 4.0f;
        field.heights.resize(static_cast<std::size_t>(field.columns) * field.rows);
        for (int r = 0; r < field.rows; ++r) {
            for (int c = 0; c < field.columns; ++c) {
                const glm::vec2 p = field.SamplePosition(c, r);
                const float hills = (static_cast<float>(noise.Fbm(p.x / 160.0 + 2.0, p.y / 160.0 + 4.0, 5)) - 0.4f) * 80.0f;
                field.Ref(c, r) = hills * glm::smoothstep(25.0f, 110.0f, glm::length(p));
            }
        }
        terrain.emplace(smmg::geometry::Terrain(field));
        house.emplace(smmg::paths::Resource("models/oras/building-small-b.glb"));

        // Copacii: cate un trunchi si o coroana (desenati unul cate unul; pentru multi copaci si multa iarba
        // folositi desenarea instantiata).
        trunk.emplace(smmg::geometry::Cylinder(0.3f, 3.0f, 8));
        crown.emplace(smmg::geometry::Cone(2.2f, 6.0f, 12));
        std::mt19937 rng(9);
        std::uniform_real_distribution<float> u(0.0f, 1.0f);
        for (int i = 0; i < 60; ++i) {
            const float a = u(rng) * 6.2832f, r = 24.0f + 150.0f * u(rng);
            const glm::vec2 p(std::cos(a) * r, std::sin(a) * r);
            if (glm::length(p - glm::vec2(-26, 30)) > 14.0f) { // nu chiar in fata camerei
                trees.push_back({p.x, field.HeightAt(p.x, p.y), p.y});
            }
        }

        // TODO (cerinta 1): vremurile (senin, innorat, ploaie, ploaie torentiala, furtuna, ninsoare, ceata, vant)
        // si tranzitia treptata dintre ele (de exemplu interpolarea parametrilor: nori, lumina, ploaie, vant...).
        // TODO (cerinta 8): o prognoza generata pentru fiecare zi, urmata automat.

        wind.emplace(audio, smmg::paths::Resource("sounds/vant.ogg"), smmg::audio::SoundOptions{.loop = true, .volume = 0.2f});
        wind->Play();
        // TODO (cerinta 4): sunetele vremii (ploaie.ogg, vant.ogg, tunet.ogg, ...), cu volumul dupa intensitate.

        cycle.hours = 9.0f;
        cycle.dayOfYear = 200;
        cycle.Recompute();
        camera.SetPosition({-26.0f, 6.0f, 30.0f});
        camera.LookAt({0.0f, 4.0f, 0.0f});
        camera.farPlane = 5000.0f;
        controller.moveSpeed = 15.0f;
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        audio.SetListener(camera.Position(), camera.Forward());
        cycle.Update(dt);
        clouds.Update(dt);
        // TODO (cerinta 5): vantul (directie si rafale) misca norii, ploaia, ceata si indoaie copacii si iarba
        // (de exemplu in vertex shader, proportional cu inaltimea varfului).
        // TODO (cerinta 6): fulgere generate procedural (de exemplu deplasarea punctului de mijloc), la momente
        // aleatoare, cu tunetul intarziat dupa distanta.
    }

    void OnRender() override
    {
        // TODO (cerinta 3): vremea schimba lumina si cerul (SkyState: lightColor, ambient, culorile cerului, ceata).
        const smmg::fx::SkyState& sky = cycle.State();
        glClearColor(sky.fogColor.r, sky.fogColor.g, sky.fogColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(camera, AspectRatio(), sky, 0.0008f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.33f, 0.5f, 0.2f, 1.0f}, .specular = 0.05f});
        scene->Draw(*house, glm::translate(glm::mat4(1.0f), {0.0f, field.HeightAt(0, 0), 0.0f}) * glm::scale(glm::mat4(1.0f), glm::vec3(6.0f)));
        for (const glm::vec3& t : trees) {
            scene->Draw(*trunk, glm::translate(glm::mat4(1.0f), t + glm::vec3(0, 1.5f, 0)), {.color = {0.36f, 0.25f, 0.15f, 1}});
            scene->Draw(*crown, glm::translate(glm::mat4(1.0f), t + glm::vec3(0, 6.0f, 0)), {.color = {0.17f, 0.33f, 0.18f, 1}});
        }
        // TODO (cerinta 2): suprafetele ude (mai inchise si mai lucioase, cu balti) intr-un shader de scena propriu.
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        clouds.Draw(camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), camera.Position(), sky);
        // TODO (cerinta 2): ploaia, ninsoarea, ceata si fulgerele, desenate dupa scena opaca.
        // TODO (cerinta 9): cel putin 60 FPS la orice intensitate (de exemplu stropii calculati in vertex shader).
        // Cerintele comune: umbre (shadow mapping).
    }

    void OnGui() override
    {
        // TODO (cerinta 7): panoul de control: pauza, reset, intensitatea vremii, tranzitia de la o vreme la alta
        // (smmg::ui::SimulationPanel are deja pauza, resetul si viteza).
        ImGui::Begin("Vremea");
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 23.99f, "%.1f");
        ImGui::SliderFloat("Nori", &clouds.coverage, 0.0f, 1.0f);
        ImGui::End();
    }

    smmg::geo::HeightField field;
    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> terrain, trunk, crown;
    std::optional<smmg::Model> house;
    std::vector<glm::vec3> trees;
    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> wind;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::fx::CloudLayer clouds{140, 5000.0f, 450.0f};
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Meteo app;
    return app.Run();
}
