// Laborator 11 - Teren procedural
//
// Codul de baza are fereastra, camera, cerul, texturile si interfata. Terenul (Terrain.cpp) si
// shaderul lui (shaders/terrain.frag) sunt de completat: cautati TODO. Cerintele sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera,
// W/A/S/D/Q/E misca camera, Shift = mai repede, R reseteaza camera.

#include "Terrain.h"

#include <array>
#include <optional>

class Lab11 : public smmg::Application {
public:
    Lab11() : Application({.title = "Lab 11 - Teren procedural"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Lab;
        using smmg::paths::Resource;
        terrainShader = smmg::gl::Shader(Lab("shaders/terrain.vert"), Lab("shaders/terrain.frag"));
        skyShader = smmg::gl::Shader(Resource("shaders/skybox.vert"), Resource("shaders/skybox.frag"));

        grass.emplace(Resource("textures/terrain/grass.png"));
        rock.emplace(Resource("textures/terrain/rock.png"));
        snow.emplace(Resource("textures/terrain/snow.png"));
        sky.emplace(SkyFaces("textures/skybox"));
        skyCube.emplace(smmg::geometry::SkyboxCube());

        terrain.Generate(settings);

        camera.farPlane = 1000.0f;
        controller.moveSpeed = 15.0f;
        glEnable(GL_DEPTH_TEST);
    }

    static std::array<std::string, 6> SkyFaces(const std::string& folder)
    {
        std::array<std::string, 6> faces;
        const std::array<const char*, 6> names = {"right", "left", "top", "bottom", "front", "back"};
        for (std::size_t i = 0; i < faces.size(); ++i) {
            faces[i] = smmg::paths::Resource(folder + "/" + names[i] + ".jpg");
        }
        return faces;
    }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);

        // TODO (cerinta 5): daca 'walk' este bifat, pozitionati camera pe teren, la inaltimea
        // terrain.GetElevation(x, z) + eyeHeight.
    }

    void OnRender() override
    {
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());

        // Frustum-ul poate fi "inghetat" ca sa vedem din alta pozitie ce sectoare au fost eliminate.
        if (!freezeFrustum) {
            frustum = Frustum::FromMatrix(projection * view);
            cullingCameraPos = camera.Position();
        }

        grass->Bind(0);
        rock->Bind(1);
        snow->Bind(2);
        terrainShader.Use();
        terrainShader.Set("uView", view);
        terrainShader.Set("uProjection", projection);
        terrainShader.Set("uViewPos", camera.Position());
        terrainShader.Set("uGrass", 0);
        terrainShader.Set("uRock", 1);
        terrainShader.Set("uSnow", 2);
        terrainShader.Set("uSnowHeight", snowHeight);
        terrainShader.Set("uRockSlope", rockSlope);
        terrainShader.Set("uShowLod", showLod);
        terrainShader.Set("uFogDensity", fog ? 0.0025f : 0.0f);

        if (wireframe) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }
        stats = terrain.Draw(terrainShader, cullingCameraPos, frustum, frustumCulling, lodDistances);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        glDepthFunc(GL_LEQUAL);
        sky->Bind(0);
        skyShader.Use();
        skyShader.Set("uView", glm::mat4(glm::mat3(view)));
        skyShader.Set("uProjection", projection);
        skyShader.Set("uSkybox", 0);
        skyCube->Draw();
        glDepthFunc(GL_LESS);
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 11", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Click dreapta + mouse: rotire, WASD/QE: miscare, Shift: repede");

        ImGui::SeparatorText("2. Relief (fBm)");
        int seed = static_cast<int>(settings.seed);
        bool changed = ImGui::InputInt("Seed", &seed);
        settings.seed = static_cast<std::uint32_t>(seed);
        changed |= ImGui::SliderInt("Octave", &settings.octaves, 1, 10);
        changed |= ImGui::SliderFloat("Persistenta", &settings.persistence, 0.2f, 0.8f);
        changed |= ImGui::SliderFloat("Lacunaritate", &settings.lacunarity, 1.5f, 3.0f);
        changed |= ImGui::SliderFloat("Inaltime", &settings.heightScale, 5.0f, 120.0f);
        changed |= ImGui::SliderFloat("Exponent", &settings.exponent, 0.5f, 4.0f);
        // Regeneram la eliberarea sliderului, nu la fiecare cadru in care este tras.
        if (changed && !ImGui::IsItemActive()) {
            dirty = true;
        }
        if (dirty && !ImGui::IsAnyItemActive()) {
            terrain.Generate(settings);
            dirty = false;
        }

        ImGui::SeparatorText("4. Texturare");
        ImGui::SliderFloat("Zapada de la", &snowHeight, 0.0f, 120.0f);
        ImGui::SliderFloat("Prag stanca (N.y)", &rockSlope, 0.5f, 0.95f);
        ImGui::Checkbox("Ceata", &fog);

        ImGui::SeparatorText("5. Mers pe teren");
        ImGui::Checkbox("Mers", &walk);
        ImGui::SameLine();
        ImGui::SliderFloat("Ochi", &eyeHeight, 0.5f, 10.0f);
        const glm::vec3 p = camera.Position();
        ImGui::Text("Pozitie (%.1f, %.1f, %.1f), teren %.2f", p.x, p.y, p.z, terrain.GetElevation(p.x, p.z));

        ImGui::SeparatorText("6. LOD si frustum culling");
        ImGui::Checkbox("Wireframe", &wireframe);
        ImGui::SameLine();
        ImGui::Checkbox("Culori LOD", &showLod);
        ImGui::Checkbox("Frustum culling", &frustumCulling);
        ImGui::SameLine();
        ImGui::Checkbox("Ingheata frustum", &freezeFrustum);
        ImGui::SliderFloat("LOD 0 pana la", &lodDistances[0], 10.0f, 300.0f);
        ImGui::SliderFloat("LOD 1 pana la", &lodDistances[1], lodDistances[0], 600.0f);
        ImGui::Text("Sectoare desenate %d / %d (LOD %d, %d, %d)", stats.sectorsDrawn,
                    stats.sectorsDrawn + stats.sectorsCulled, stats.sectorsPerLod[0], stats.sectorsPerLod[1],
                    stats.sectorsPerLod[2]);
        ImGui::Text("Triunghiuri: %zu", stats.triangles);
        ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
        ImGui::End();
    }

    smmg::gl::Shader terrainShader;
    smmg::gl::Shader skyShader;
    std::optional<smmg::gl::Texture2D> grass, rock, snow;
    std::optional<smmg::gl::Cubemap> sky;
    std::optional<smmg::Mesh> skyCube;

    Terrain terrain;
    TerrainSettings settings;
    TerrainStats stats;
    Frustum frustum;
    glm::vec3 cullingCameraPos{0.0f};

    smmg::Camera camera{{-200.0f, 90.0f, 200.0f}, -45.0f, -20.0f};
    smmg::CameraController controller{camera};

    bool dirty = false;
    bool walk = false;
    float eyeHeight = 1.8f;
    float snowHeight = 48.0f;
    float rockSlope = 0.78f;
    bool fog = true;
    bool wireframe = false;
    bool showLod = false;
    bool frustumCulling = true;
    bool freezeFrustum = false;
    std::array<float, Terrain::kLodCount - 1> lodDistances{80.0f, 200.0f};
};

int main()
{
    Lab11 app;
    return app.Run();
}
