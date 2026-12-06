// Proiect 23 - Recrearea luptelor istorice. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>
#include <vector>

namespace {

struct Soldier {
    glm::vec3 pos;
    int army;   // 0 = rosu, 1 = albastru
    int type;   // 0 = infanterie, 1 = arcasi, 2 = cavalerie
};

} // namespace

class Battle : public smmg::Application {
public:
    Battle() : Application({.title = "Proiect 23 - Recrearea luptelor istorice"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // Campul de lupta: 800 m x 800 m, cu un deal in nord (ca la Hastings).
        field.columns = field.rows = 201;
        field.cellSize = 4.0f;
        field.heights.resize(field.columns * field.rows);
        for (int r = 0; r < field.rows; ++r) {
            for (int c = 0; c < field.columns; ++c) {
                const glm::vec2 p = field.SamplePosition(c, r);
                field.Ref(c, r) = 18.0f * std::exp(-glm::dot(p - glm::vec2(0, -120), p - glm::vec2(0, -120)) / (2.0f * 110.0f * 110.0f));
            }
        }
        terrain.emplace(smmg::geometry::Terrain(field));

        // Modelele din resources/models/lupta (generate cu tools/make_soldiers.py), cate unul pentru fiecare armata.
        // Toate au aceeasi textura, deci se pot desena instantiat (Mesh::DrawInstanced).
        const char* names[2][3] = {{"infanterist_rosu", "arcas_rosu", "calaret_rosu"},
                                   {"infanterist_albastru", "arcas_albastru", "calaret_albastru"}};
        for (int a = 0; a < 2; ++a) {
            for (int t = 0; t < 3; ++t) {
                models[a][t].emplace(smmg::paths::Resource(std::string("models/lupta/") + names[a][t] + ".obj"));
            }
        }

        // TODO (cerinta 1): editorul campului de lupta (terenul, pozitia armatelor, obiectivele).
        // TODO (cerinta 2): compozitia armatelor (infanterie, cavalerie, arcasi), configurata de utilizator.
        for (int a = 0; a < 2; ++a) {
            for (int i = 0; i < 60; ++i) {
                const float x = (i % 20 - 9.5f) * 1.6f, z = (a ? 120.0f : -120.0f) + (i / 20) * 1.8f * (a ? 1.0f : -1.0f);
                soldiers.push_back({{x, field.HeightAt(x, z), z}, a, i / 20});
            }
        }

        march.emplace(audio, smmg::paths::Resource("sounds/pasi.ogg"), smmg::audio::SoundOptions{.loop = true, .volume = 0.4f});
        march->Play();

        cycle.hours = 11.0f;
        cycle.Recompute();
        camera.SetPosition({-45.0f, 25.0f, 175.0f});
        camera.LookAt({0.0f, 2.0f, 60.0f});
        camera.farPlane = 3000.0f;
        controller.moveSpeed = 30.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 3): AI-ul unitatilor: se deplaseaza spre inamic, ataca la distanta potrivita, se opresc
        // cand sunt blocate.
        // TODO (cerinta 5): simularea luptei: puterea de atac, distanta, apararea, acuratetea, modificatorii de teren.
        audio.SetListener(camera.Position(), camera.Forward());
        cycle.Update(dt);
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        glClearColor(sky.fogColor.r, sky.fogColor.g, sky.fogColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(camera, AspectRatio(), sky, 0.001f);
        scene->Draw(*terrain, glm::mat4(1.0f), {.color = {0.38f, 0.55f, 0.25f, 1.0f}, .specular = 0.0f});
        // TODO (cerinta 8): cel putin 100 de unitati fara probleme de performanta: desenati soldatii instantiat
        // (un buffer cu matricele lor si glDrawElementsInstanced), nu cate un apel de desenare pentru fiecare.
        for (const Soldier& s : soldiers) {
            const float yaw = s.army ? 180.0f : 0.0f;
            scene->Draw(*models[s.army][s.type], glm::translate(glm::mat4(1.0f), s.pos) *
                                                      glm::rotate(glm::mat4(1.0f), glm::radians(yaw), glm::vec3(0, 1, 0)));
        }
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        // Cerintele comune: umbre (shadow mapping), nori (fx::CloudLayer).
    }

    void OnGui() override
    {
        // TODO (cerinta 4): parametrii de tactica (marimea armatelor, formatia, morala, vremea, plasarea, terenul).
        // TODO (cerinta 6): start, pauza, resetare si viteza simularii (smmg::ui::SimulationPanel).
        // TODO (cerinta 7): statistici in timp real: soldati ramasi pe tipuri, raniti, timpul, terenul controlat.
        ImGui::Begin("Batalia");
        ImGui::Text("%zu soldati", soldiers.size());
        ImGui::End();
    }

    smmg::geo::HeightField field;
    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> terrain;
    std::optional<smmg::Model> models[2][3];
    std::vector<Soldier> soldiers;
    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> march;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Battle app;
    return app.Run();
}
