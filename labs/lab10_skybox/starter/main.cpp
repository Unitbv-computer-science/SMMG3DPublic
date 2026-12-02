// Laborator 10 - Skybox si maparea mediului
//
// Codul de baza deseneaza o sfera si un cub cu o culoare simpla, pe fundal gri.
// Rezolvati cerintele marcate cu TODO. Cerintele complete sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera,
// W/A/S/D/Q/E misca camera, R reseteaza camera.

#include <smmg/smmg.h>

#include <array>
#include <optional>
#include <string>

namespace {

// TODO (cerinta 1): incarcati o textura cubica din 6 imagini aflate in resources/<folder>.
// Fetele se numesc right, left, top, bottom, front, back (.jpg) si corespund, in aceasta ordine,
// constantelor GL_TEXTURE_CUBE_MAP_POSITIVE_X + i (i = 0..5).
//  - imaginea se citeste cu smmg::gl::ReadImage(path, 3, false) (3 canale RGB, fara intoarcere)
//  - fiecare fata se incarca cu glTexImage2D
//  - setati filtrarea GL_LINEAR si GL_CLAMP_TO_EDGE pe S, T si R
GLuint LoadCubemap(const std::string& folder)
{
    (void)folder;
    return 0;
}

struct Material {
    const char* name;
    float ior;
};

constexpr std::array<Material, 3> kMaterials = {{{"Apa", 1.33f}, {"Sticla", 1.52f}, {"Diamant", 2.42f}}};

} // namespace

class Lab10 : public smmg::Application {
public:
    Lab10() : Application({.title = "Lab 10 - Skybox si maparea mediului"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Lab;
        skyShader = smmg::gl::Shader(Lab("shaders/skybox.vert"), Lab("shaders/skybox.frag"));
        envShader = smmg::gl::Shader(Lab("shaders/environment.vert"), Lab("shaders/environment.frag"));

        dayCubemap = LoadCubemap("textures/skybox");
        // TODO (cerinta 6): incarcati si cerul de noapte din "textures/skybox_night".

        skyCube.emplace(smmg::geometry::SkyboxCube());
        sphere.emplace(smmg::geometry::Sphere(1.0f, 96, 48));
        box.emplace(smmg::geometry::Box(1.2f, 1.2f, 1.2f));

        clearColor = {0.35f, 0.35f, 0.38f};
        glEnable(GL_DEPTH_TEST);
    }

    void OnShutdown() override
    {
        glDeleteTextures(1, &dayCubemap);
        glDeleteTextures(1, &nightCubemap);
    }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        angle += deltaTime * 20.0f;
    }

    void OnRender() override
    {
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());

        // Unitatea 0: cerul de zi, unitatea 1: cerul de noapte.
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, dayCubemap);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, nightCubemap);

        envShader.Use();
        envShader.Set("uView", view);
        envShader.Set("uProjection", projection);
        envShader.Set("uCameraPos", camera.Position());
        envShader.Set("uDay", 0);
        envShader.Set("uNight", 1);
        envShader.Set("uNightFactor", nightFactor);
        envShader.Set("uMode", mode);
        envShader.Set("uIor", kMaterials[material].ior);

        smmg::Transform t;
        t.position = {-1.3f, 0.0f, 0.0f};
        DrawObject(*sphere, t.Matrix());

        t.position = {1.4f, 0.0f, 0.0f};
        t.SetEulerDegrees({angle * 0.5f, angle, 0.0f});
        DrawObject(*box, t.Matrix());

        // TODO (cerinta 2): desenati skybox-ul cu skyShader, ULTIMUL, dupa toate obiectele.
        //  - matricea de vizualizare fara translatie: glm::mat4(glm::mat3(view))
        //  - adancimea skybox-ului este 1.0 (vezi skybox.vert), deci folositi glDepthFunc(GL_LEQUAL)
        //    pe durata desenarii si reveniti apoi la GL_LESS
        //  - skyCube->Draw();
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 10", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Click dreapta + mouse: rotire, WASD/QE: miscare");
        ImGui::SeparatorText("Efect");
        ImGui::RadioButton("3. Reflexie", &mode, 0);
        ImGui::RadioButton("4. Refractie", &mode, 1);
        ImGui::RadioButton("5. Fresnel", &mode, 2);
        ImGui::SeparatorText("Material (indice de refractie)");
        for (int i = 0; i < static_cast<int>(kMaterials.size()); ++i) {
            ImGui::RadioButton(kMaterials[i].name, &material, i);
            ImGui::SameLine();
            ImGui::Text("n = %.2f", kMaterials[i].ior);
        }
        ImGui::SeparatorText("6. Zi si noapte");
        ImGui::SliderFloat("Noapte", &nightFactor, 0.0f, 1.0f);
        ImGui::End();
    }

    void DrawObject(const smmg::Mesh& mesh, const glm::mat4& model)
    {
        envShader.Set("uModel", model);
        envShader.Set("uNormalMatrix", smmg::Transform::NormalMatrix(model));
        mesh.Draw();
    }

    smmg::gl::Shader skyShader;
    smmg::gl::Shader envShader;
    GLuint dayCubemap = 0;
    GLuint nightCubemap = 0;
    std::optional<smmg::Mesh> skyCube, sphere, box;
    smmg::Camera camera{{0.0f, 0.3f, 5.0f}};
    smmg::CameraController controller{camera};
    int mode = 0;
    int material = 1;
    float nightFactor = 0.0f;
    float angle = 0.0f;
};

int main()
{
    Lab10 app;
    return app.Run();
}
