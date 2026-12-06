// Proiect 24 - Modul de dialog. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>
#include <string>
#include <vector>

namespace {

struct Villager {
    std::string name;
    const char* model;
    glm::vec3 pos;
    float yaw; // grade, 0 = spre +Z
};

} // namespace

class Dialog : public smmg::Application {
public:
    Dialog() : Application({.title = "Proiect 24 - Modul de dialog"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        ground.emplace(smmg::geometry::Grid(120.0f, 120.0f, 1, 1));
        // Fontul cu diacritice (DejaVu Serif, redus la literele latine): se adauga inainte de primul cadru.
        static const ImWchar ranges[] = {0x0020, 0x017F, 0x0218, 0x021B, 0x2013, 0x2026, 0};
        ImGuiIO& io = ImGui::GetIO();
        io.FontDefault = io.Fonts->AddFontFromFileTTF(smmg::paths::Resource("fonts/DejaVuSerif-ro.ttf").c_str(), 17.0f, nullptr, ranges);

        // Satenii din resources/models/sat (generati cu tools/make_villagers.py), cu fata spre +Z.
        villagers = {{"Ilie, hangiul", "hangiu", {-12, 0, -4}, 30},     {"Toma, fierarul", "fierar", {12, 0, -3}, -40},
                     {"Ana, negustoreasa", "negustoreasa", {8, 0, 10}, 200}, {"Radu, strajerul", "strajer", {3, 0, 22}, 180},
                     {"Mosul Vasile", "batran", {-4, 0, 4}, 120}};
        for (const Villager& v : villagers) {
            models.emplace_back(smmg::paths::Resource(std::string("models/sat/") + v.model + ".obj"));
        }
        player.emplace(smmg::paths::Resource("models/sat/calator.obj"));
        inn.emplace(smmg::paths::Resource("models/oras/building-small-a.glb"));

        birds.emplace(audio, smmg::paths::Resource("sounds/pasari.ogg"), smmg::audio::SoundOptions{.loop = true, .volume = 0.3f});
        birds->Play();
        cycle.hours = 15.0f;
        cycle.Recompute();
        camera.farPlane = 1000.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        const auto& in = GetInput();
        // Calatorul: W / S inainte si inapoi, A / D se intoarce; camera il urmareste din spate.
        const float turn = (in.IsKeyDown(GLFW_KEY_A) ? 1.0f : 0.0f) - (in.IsKeyDown(GLFW_KEY_D) ? 1.0f : 0.0f);
        const float move = (in.IsKeyDown(GLFW_KEY_W) ? 1.0f : 0.0f) - (in.IsKeyDown(GLFW_KEY_S) ? 1.0f : 0.0f);
        yaw += turn * 2.0f * dt;
        const glm::vec3 fwd(std::sin(yaw), 0.0f, std::cos(yaw));
        pos += fwd * move * 3.5f * dt;
        camera.SetPosition(pos - fwd * 5.0f + glm::vec3(0, 2.6f, 0));
        camera.LookAt(pos + glm::vec3(0, 1.5f, 0) + fwd * 2.0f);

        // Cel mai apropiat satean; E incepe conversatia.
        nearest = -1;
        for (int i = 0; i < static_cast<int>(villagers.size()); ++i) {
            if (glm::distance(villagers[i].pos, pos) < 3.0f) {
                nearest = i;
            }
        }
        if (nearest >= 0 && in.WasKeyPressed(GLFW_KEY_E)) {
            talking = nearest;
        }
        // TODO (cerinta 1): dialogul se citeste dintr-un fisier binar (noduri cu text, urmatorul nod, emitator, alegeri).
        // TODO (cerinta 3): alegerile duc pe ramuri diferite ale dialogului.
        // TODO (cerinta 4): alegeri conditionate (un obiect, o sarcina terminata, o alegere dintr-o conversatie trecuta).
        // TODO (cerinta 5): evenimente (sarcini, obiecte, magazin, experienta).
        // TODO (cerinta 6): starea dialogului se salveaza si se reia la urmatoarea pornire.
        audio.SetListener(camera.Position(), camera.Forward());
        cycle.Update(dt);
    }

    void OnRender() override
    {
        const auto& sky = cycle.State();
        glClearColor(sky.fogColor.r, sky.fogColor.g, sky.fogColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        scene->Begin(camera, AspectRatio(), sky, 0.002f);
        scene->Draw(*ground, glm::mat4(1.0f), {.color = {0.4f, 0.55f, 0.28f, 1.0f}, .specular = 0.0f});
        scene->Draw(*inn, glm::translate(glm::mat4(1.0f), {-18.0f, 0.0f, -10.0f}) * glm::scale(glm::mat4(1.0f), glm::vec3(8.0f)));
        for (std::size_t i = 0; i < villagers.size(); ++i) {
            scene->Draw(models[i], glm::translate(glm::mat4(1.0f), villagers[i].pos) *
                                       glm::rotate(glm::mat4(1.0f), glm::radians(villagers[i].yaw), glm::vec3(0, 1, 0)));
        }
        scene->Draw(*player, glm::translate(glm::mat4(1.0f), pos) * glm::rotate(glm::mat4(1.0f), yaw, glm::vec3(0, 1, 0)));
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        // Cerintele comune: umbre (shadow mapping), nori (fx::CloudLayer).
    }

    void OnGui() override
    {
        // TODO (cerinta 2): cutia de dialog cu numele emitatorului, portretul (optional), textul, alegerile si butonul
        // de continuare, cu un design propriu (texturi facute in Blender sau in alt program de design).
        // TODO (cerinta 7): editorul vizual: dialogul ca graf de noduri; alegand un nod, i se editeaza continutul.
        if (nearest >= 0 && talking < 0) {
            ImGui::SetNextWindowPos(ImVec2(Width() * 0.5f - 120.0f, Height() - 80.0f));
            ImGui::Begin("##indiciu", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::Text("E: vorbește cu %s", villagers[nearest].name.c_str());
            ImGui::End();
        }
        if (talking >= 0) {
            ImGui::SetNextWindowPos(ImVec2(20.0f, Height() - 180.0f));
            ImGui::SetNextWindowSize(ImVec2(Width() - 40.0f, 160.0f));
            ImGui::Begin("##dialog", nullptr, ImGuiWindowFlags_NoDecoration);
            ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.4f, 1.0f), "%s", villagers[talking].name.c_str());
            ImGui::TextWrapped("Bună ziua, drumețule! Ce vânt te aduce prin satul nostru?");
            if (ImGui::Button("Continuă")) {
                talking = -1;
            }
            ImGui::End();
        }
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> ground;
    std::vector<Villager> villagers;
    std::vector<smmg::Model> models;
    std::optional<smmg::Model> player, inn;
    glm::vec3 pos{0.0f, 0.0f, 14.0f};
    float yaw = 3.1416f;
    int nearest = -1, talking = -1;
    smmg::audio::AudioEngine audio;
    std::optional<smmg::audio::Sound> birds;
    smmg::fx::DayNightCycle cycle;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
};

int main()
{
    Dialog app;
    return app.Run();
}
