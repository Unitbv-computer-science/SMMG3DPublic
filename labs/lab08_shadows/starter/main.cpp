// Laborator 8 - Shadow mapping
//
// Codul de baza deseneaza scena luminata Blinn-Phong, fara umbre. Rezolvati cerintele marcate cu
// TODO (aici si in shaders/shadow.frag). Cerintele complete sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera, WASD/QE misca camera.

#include <smmg/smmg.h>

#include <glm/gtc/matrix_transform.hpp>

#include <array>
#include <cmath>
#include <optional>

namespace {

struct Crate {
    glm::vec3 position;
    glm::vec3 eulerDegrees;
    float scale;
};

const std::array<Crate, 3> kCrates = {{
    {{0.0f, 1.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, 0.5f},
    {{2.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, 0.5f},
    {{-1.0f, 0.0f, 2.0f}, {60.0f, 0.0f, 60.0f}, 0.25f},
    // TODO (cerinta 1): inca trei cuburi, cu pozitii, orientari si dimensiuni diferite
    // (si modificati dimensiunea tabloului).
}};

constexpr std::array<int, 3> kShadowSizes = {1024, 2048, 4096};

} // namespace

class Lab08 : public smmg::Application {
public:
    Lab08() : Application({.title = "Lab 8 - Shadow mapping"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Lab;
        using smmg::paths::Resource;
        depthShader = smmg::gl::Shader(Lab("shaders/depth.vert"), Lab("shaders/depth.frag"));
        shadowShader = smmg::gl::Shader(Lab("shaders/shadow.vert"), Lab("shaders/shadow.frag"));
        cube.emplace(smmg::geometry::Box(2.0f, 2.0f, 2.0f));
        floor.emplace(smmg::geometry::Grid(50.0f, 50.0f, 1, 1));
        wood.emplace(Resource("textures/wood.png"), smmg::gl::TextureOptions{.srgb = false});
        crate.emplace(Resource("textures/container.jpg"));
        CreateShadowMap();
        glEnable(GL_DEPTH_TEST);
    }

    // TODO (cerinta 1): shadowMap.emplace(latime, inaltime, smmg::gl::Framebuffer::Kind::DepthOnly), cu
    // dimensiunea kShadowSizes[shadowSize]. Un framebuffer DepthOnly are doar textura de adancime.
    void CreateShadowMap() {}

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        // TODO (cerinta 6): tasta L porneste rotatia luminii, tasta K o opreste.
        if (rotateLight) {
            lightAngle += deltaTime * 0.5f;
        }
    }

    glm::vec3 LightPosition() const
    {
        return {lightRadius * std::cos(lightAngle), lightHeight, lightRadius * std::sin(lightAngle)};
    }

    // Lumina directionala: proiectie ortografica (razele sunt paralele) care cuprinde scena.
    glm::mat4 LightSpaceMatrix() const
    {
        // TODO (cerinta 1): proiectia ortografica glm::ortho(-orthoSize, orthoSize, -orthoSize, orthoSize,
        // 1.0f, lightFar) inmultita cu matricea de vizualizare a luminii, glm::lookAt(pozitia luminii,
        // originea, axa OY).
        return glm::mat4(1.0f);
    }

    void OnRender() override
    {
        const glm::mat4 lightSpace = LightSpaceMatrix();

        // TODO (cerinta 1): pasul 1 - adancimea scenei vazuta de lumina:
        //  - shadowMap->Bind() (seteaza si viewport-ul la dimensiunea hartii) si glClear(GL_DEPTH_BUFFER_BIT);
        //  - depthShader.Use(), uLightSpace = lightSpace, DrawScene(depthShader).
        // Bonus: in acest pas desenati doar fetele din spate (glCullFace(GL_FRONT)) cand cullFront.

        // Pasul 2 (cerinta 2): scena normala, cu testul de umbra.
        smmg::gl::Framebuffer::BindDefault(Width(), Height());
        shadowShader.Use();
        shadowShader.Set("uView", camera.ViewMatrix());
        shadowShader.Set("uProjection", camera.ProjectionMatrix(AspectRatio()));
        shadowShader.Set("uViewPos", camera.Position());
        shadowShader.Set("uLightPos", LightPosition());
        shadowShader.Set("uLightSpace", lightSpace);
        shadowShader.Set("uDiffuseMap", 0);
        shadowShader.Set("uShadowMap", 1);
        shadowShader.Set("uShadows", shadows);
        shadowShader.Set("uBiasMode", biasMode);
        shadowShader.Set("uBias", bias);
        shadowShader.Set("uClipOutside", clipOutside);
        shadowShader.Set("uPcfRadius", pcfRadius);
        // TODO (cerinta 2): legati textura de adancime a hartii pe unitatea 1 (shadowMap->Depth()->Bind(1)).
        DrawScene(shadowShader);
    }

    void DrawScene(const smmg::gl::Shader& shader)
    {
        wood->Bind(0);
        shader.Set("uTiling", glm::vec2(10.0f));
        SetModel(shader, glm::translate(glm::mat4(1.0f), {0.0f, -0.5f, 0.0f}));
        floor->Draw();

        crate->Bind(0);
        shader.Set("uTiling", glm::vec2(1.0f));
        for (const Crate& c : kCrates) {
            smmg::Transform t;
            t.position = c.position;
            t.SetEulerDegrees(c.eulerDegrees);
            t.scale = glm::vec3(c.scale);
            SetModel(shader, t.Matrix());
            cube->Draw();
        }
    }

    static void SetModel(const smmg::gl::Shader& shader, const glm::mat4& model)
    {
        shader.Set("uModel", model);
        shader.Set("uNormalMatrix", smmg::Transform::NormalMatrix(model));
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 8", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("L / K: porneste / opreste lumina, click dreapta + mouse, WASD/QE");
        ImGui::Checkbox("Umbre", &shadows);
        ImGui::SeparatorText("3. Acnee");
        ImGui::RadioButton("Fara bias", &biasMode, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Fix", &biasMode, 1);
        ImGui::SameLine();
        ImGui::RadioButton("Dupa panta", &biasMode, 2);
        ImGui::SliderFloat("Bias", &bias, 0.0f, 0.05f, "%.4f");
        ImGui::Checkbox("Bonus: cull front faces", &cullFront);
        ImGui::SeparatorText("4. In afara frustum-ului luminii");
        ImGui::Checkbox("Fara umbra dincolo de far", &clipOutside);
        ImGui::SliderFloat("Far lumina", &lightFar, 5.0f, 40.0f);
        ImGui::SliderFloat("Latime volum", &orthoSize, 3.0f, 30.0f);
        ImGui::SeparatorText("5. Rezolutie si PCF");
        if (ImGui::Combo("Shadow map", &shadowSize, "1024 x 1024\0" "2048 x 2048\0" "4096 x 4096\0")) {
            CreateShadowMap();
        }
        ImGui::SliderInt("Raza PCF", &pcfRadius, 0, 3);
        ImGui::SeparatorText("6. Lumina");
        ImGui::Checkbox("Se roteste", &rotateLight);
        ImGui::SliderFloat("Raza", &lightRadius, 1.0f, 10.0f);
        ImGui::SliderFloat("Inaltime", &lightHeight, 2.0f, 15.0f);
        if (shadowMap) {
            ImGui::Text("Harta de adancime (vazuta de lumina):");
            ImGui::Image(static_cast<ImTextureID>(shadowMap->Depth()->Id()), ImVec2(200, 200), ImVec2(0, 1),
                         ImVec2(1, 0));
        }
        ImGui::End();
    }

    smmg::gl::Shader depthShader, shadowShader;
    std::optional<smmg::Mesh> cube, floor;
    std::optional<smmg::gl::Texture2D> wood, crate;
    std::optional<smmg::gl::Framebuffer> shadowMap;
    smmg::Camera camera{{-2.0f, 5.0f, 9.0f}, -80.0f, -28.0f};
    smmg::CameraController controller{camera};

    bool shadows = true;
    int biasMode = 2;
    float bias = 0.005f;
    bool cullFront = false;
    bool clipOutside = true;
    int pcfRadius = 1;
    int shadowSize = 1;
    bool rotateLight = true;
    float lightAngle = 0.8f;
    float lightRadius = 4.0f;
    float lightHeight = 6.0f;
    float lightFar = 20.0f;
    float orthoSize = 10.0f;
};

int main()
{
    Lab08 app;
    return app.Run();
}
