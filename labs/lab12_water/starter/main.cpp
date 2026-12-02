// Laborator 12 - Apa
//
// Codul de baza deseneaza o insula, cerul si interfata. Apa este de facut: cautati TODO in acest
// fisier si in shaders/water.vert, shaders/water.frag si shaders/terrain.vert.
// Cerintele sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera,
// W/A/S/D/Q/E misca camera, Shift = mai repede, R reseteaza camera.

#include <smmg/smmg.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>

namespace {

constexpr float kTerrainSize = 512.0f;
constexpr unsigned int kTerrainCells = 256;
constexpr float kWaterSize = 1000.0f;
constexpr unsigned int kWaterCells = 500;
constexpr float kWaterCell = kWaterSize / kWaterCells;

// O insula: relieful din laboratorul 11, coborat spre margini sub nivelul apei.
smmg::MeshData BuildIsland()
{
    smmg::MeshData data = smmg::geometry::Grid(kTerrainSize, kTerrainSize, kTerrainCells, kTerrainCells);
    const smmg::PerlinNoise noise(2027u);

    float lo = 1e9f, hi = -1e9f;
    for (smmg::Vertex& v : data.vertices) {
        v.position.y = static_cast<float>(noise.Fbm(v.position.x / 140.0, v.position.z / 140.0, 6));
        lo = std::min(lo, v.position.y);
        hi = std::max(hi, v.position.y);
    }
    for (smmg::Vertex& v : data.vertices) {
        const float n = (v.position.y - lo) / (hi - lo);
        const float r = glm::length(glm::vec2(v.position.x, v.position.z)) / (kTerrainSize * 0.5f);
        const float land = 1.0f - glm::smoothstep(0.45f, 0.95f, r);
        v.position.y = 70.0f * std::pow(n, 1.8f) * land - 25.0f * (1.0f - land);
        v.texCoords = glm::vec2(v.position.x, v.position.z); // in metri
    }
    data.ComputeNormals();
    return data;
}

std::array<std::string, 6> SkyFaces(const std::string& folder)
{
    std::array<std::string, 6> faces;
    const std::array<const char*, 6> names = {"right", "left", "top", "bottom", "front", "back"};
    for (std::size_t i = 0; i < faces.size(); ++i) {
        faces[i] = smmg::paths::Resource(folder + "/" + names[i] + ".jpg");
    }
    return faces;
}

} // namespace

class Lab12 : public smmg::Application {
public:
    Lab12() : Application({.title = "Lab 12 - Apa"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Lab;
        using smmg::paths::Resource;
        terrainShader = smmg::gl::Shader(Lab("shaders/terrain.vert"), Lab("shaders/terrain.frag"));
        waterShader = smmg::gl::Shader(Lab("shaders/water.vert"), Lab("shaders/water.frag"));
        skyShader = smmg::gl::Shader(Resource("shaders/skybox.vert"), Resource("shaders/skybox.frag"));

        grass.emplace(Resource("textures/terrain/grass.png"));
        rock.emplace(Resource("textures/terrain/rock.png"));
        sand.emplace(Resource("textures/terrain/sand.png"));
        dudv.emplace(Resource("textures/water/dudv.png"));
        normalMap.emplace(Resource("textures/water/normal.png"));
        sky.emplace(SkyFaces("textures/skybox"));

        island.emplace(BuildIsland());
        skyCube.emplace(smmg::geometry::SkyboxCube());
        // TODO (cerinta 1): planul apei, o grila densa de kWaterSize x kWaterSize metri cu
        // kWaterCells x kWaterCells celule (smmg::geometry::Grid). Valurile vor deplasa varfurile.

        CreateFramebuffers(Width(), Height());

        camera.farPlane = 1500.0f;
        controller.moveSpeed = 12.0f;
        glEnable(GL_DEPTH_TEST);
    }

    // TODO (cerinta 4): creati reflectionFbo si refractionFbo (smmg::gl::Framebuffer), la jumatate din
    // rezolutia ferestrei.
    void CreateFramebuffers(int width, int height)
    {
        (void)width;
        (void)height;
    }

    void OnResize(int width, int height) override { CreateFramebuffers(width, height); }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        if (animate) {
            waterTime += deltaTime;
        }
    }

    void OnRender() override
    {
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());

        // TODO (cerinta 4): inainte de scena finala, randati in doua framebuffer-e:
        //  a) reflexia: o copie a camerei, oglindita fata de apa (y -> 2 * waterLevel - y si
        //     pitch -> -pitch, cu Rotate(0, -2 * pitch)). Desenati terenul doar deasupra apei
        //     (plan de taiere (0, 1, 0, -waterLevel)) si cerul.
        //  b) refractia: camera normala, terenul doar sub apa (plan (0, -1, 0, waterLevel)).
        // Planul de taiere functioneaza doar cu glEnable(GL_CLIP_DISTANCE0) (si gl_ClipDistance in
        // terrain.vert). Nu uitati glClear dupa Bind() si glDisable(GL_CLIP_DISTANCE0) la final.

        // Scena finala.
        smmg::gl::Framebuffer::BindDefault(Width(), Height());
        const glm::mat4 view = camera.ViewMatrix();
        DrawTerrain(view, projection, camera.Position(), {0.0f, 1.0f, 0.0f, 1e6f});
        DrawWater(view, projection);
        DrawSky(view, projection);
    }

    void DrawTerrain(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye, const glm::vec4& clip)
    {
        grass->Bind(0);
        rock->Bind(1);
        sand->Bind(2);
        terrainShader.Use();
        terrainShader.Set("uView", view);
        terrainShader.Set("uProjection", projection);
        terrainShader.Set("uViewPos", eye);
        terrainShader.Set("uClipPlane", clip);
        terrainShader.Set("uGrass", 0);
        terrainShader.Set("uRock", 1);
        terrainShader.Set("uSand", 2);
        terrainShader.Set("uWaterLevel", waterLevel);
        terrainShader.Set("uLightDir", lightDir);
        island->Draw();
    }

    void DrawSky(const glm::mat4& view, const glm::mat4& projection)
    {
        glDepthFunc(GL_LEQUAL);
        sky->Bind(0);
        skyShader.Use();
        skyShader.Set("uView", glm::mat4(glm::mat3(view)));
        skyShader.Set("uProjection", projection);
        skyShader.Set("uSkybox", 0);
        skyCube->Draw();
        glDepthFunc(GL_LESS);
    }

    void DrawWater(const glm::mat4& view, const glm::mat4& projection)
    {
        if (!water) {
            return;
        }
        if (reflectionFbo && refractionFbo) {
            reflectionFbo->Color()->Bind(0);
            refractionFbo->Color()->Bind(1);
            refractionFbo->Depth()->Bind(4);
        }
        dudv->Bind(2);
        normalMap->Bind(3);

        waterShader.Use();
        waterShader.Set("uView", view);
        waterShader.Set("uProjection", projection);
        waterShader.Set("uViewPos", camera.Position());
        waterShader.Set("uLightDir", lightDir);
        waterShader.Set("uWaterLevel", waterLevel);
        waterShader.Set("uTime", waterTime);
        waterShader.Set("uWaveMode", waveMode);
        waterShader.Set("uWaveScale", waveScale);
        waterShader.Set("uDistortion", distortion);
        waterShader.Set("uUseMaps", useMaps);
        waterShader.Set("uUseFresnel", useFresnel);
        waterShader.Set("uReflection", 0);
        waterShader.Set("uRefraction", 1);
        waterShader.Set("uDudv", 2);
        waterShader.Set("uNormalMap", 3);
        waterShader.Set("uRefractionDepth", 4);
        waterShader.Set("uNear", camera.nearPlane);
        waterShader.Set("uFar", camera.farPlane);
        for (int i = 0; i < static_cast<int>(waves.size()); ++i) {
            waterShader.Set("uWaves[" + std::to_string(i) + "]", waves[i]);
        }
        // Grila apei urmareste camera in pasi de o celula, ca varfurile sa nu "alunece".
        const glm::vec2 cam(camera.Position().x, camera.Position().z);
        waterShader.Set("uGridOffset", glm::floor(cam / kWaterCell) * kWaterCell);
        water->Draw();
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 12", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Click dreapta + mouse: rotire, WASD/QE: miscare, Shift: repede");
        ImGui::SliderFloat("Nivelul apei", &waterLevel, -5.0f, 30.0f);

        ImGui::SeparatorText("2. Valuri");
        ImGui::RadioButton("Plan", &waveMode, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Sinusoide", &waveMode, 1);
        ImGui::SameLine();
        ImGui::RadioButton("Gerstner", &waveMode, 2);
        ImGui::SliderFloat("Inaltime valuri", &waveScale, 0.0f, 1.8f);
        ImGui::Checkbox("Animatie", &animate);
        if (ImGui::TreeNode("Parametrii valurilor (directie, lungime, abruptete)")) {
            for (int i = 0; i < static_cast<int>(waves.size()); ++i) {
                ImGui::PushID(i);
                ImGui::DragFloat2("Directie", &waves[i].x, 0.01f, -1.0f, 1.0f);
                ImGui::SliderFloat("Lungime", &waves[i].z, 2.0f, 60.0f);
                ImGui::SliderFloat("Abruptete", &waves[i].w, 0.0f, 0.3f);
                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::TreePop();
        }

        ImGui::SeparatorText("5. Detalii");
        ImGui::Checkbox("DuDv si normale", &useMaps);
        ImGui::SameLine();
        ImGui::Checkbox("Fresnel", &useFresnel);
        ImGui::SliderFloat("Distorsiune", &distortion, 0.0f, 0.06f);

        ImGui::SeparatorText("4. Framebuffer-e");
        // Texturile randate au originea jos, deci intoarcem coordonatele pe verticala.
        if (reflectionFbo && refractionFbo) {
            const ImVec2 size(192.0f, 108.0f);
            ImGui::Image(static_cast<ImTextureID>(reflectionFbo->Color()->Id()), size, ImVec2(0, 1), ImVec2(1, 0));
            ImGui::SameLine();
            ImGui::Image(static_cast<ImTextureID>(refractionFbo->Color()->Id()), size, ImVec2(0, 1), ImVec2(1, 0));
            ImGui::Text("Reflexie                    Refractie");
        }
        ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
        ImGui::End();
    }

    smmg::gl::Shader terrainShader, waterShader, skyShader;
    std::optional<smmg::gl::Texture2D> grass, rock, sand, dudv, normalMap;
    std::optional<smmg::gl::Cubemap> sky;
    std::optional<smmg::Mesh> island, water, skyCube;
    std::optional<smmg::gl::Framebuffer> reflectionFbo, refractionFbo;

    smmg::Camera camera{{-170.0f, 28.0f, 190.0f}, -40.0f, -8.0f};
    smmg::CameraController controller{camera};

    glm::vec3 lightDir = glm::normalize(glm::vec3(0.35f, -0.45f, -0.8f));
    float waterLevel = 8.0f;
    float waterTime = 0.0f;
    bool animate = true;
    int waveMode = 0;
    float waveScale = 1.0f;
    float distortion = 0.02f;
    bool useMaps = true;
    bool useFresnel = true;
    // Directie (x, z), lungime de unda in metri, abruptete. Suma abruptetilor < 1 la Gerstner.
    std::array<glm::vec4, 4> waves = {{
        {1.0f, 0.3f, 24.0f, 0.16f},
        {0.4f, 1.0f, 13.0f, 0.14f},
        {-0.6f, 0.8f, 8.0f, 0.10f},
        {0.9f, -0.5f, 6.0f, 0.08f},
    }};
};

int main()
{
    Lab12 app;
    return app.Run();
}
