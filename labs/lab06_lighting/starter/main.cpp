// Laborator 6 - Lumina Blinn-Phong si tipuri de lumina
//
// Codul de baza trimite toate variabilele uniforme in shader, dar shaders/lit.frag coloreaza
// obiectele uniform. Rezolvati cerintele marcate cu TODO; cerintele complete sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera, WASD/QE misca camera.

#include <smmg/smmg.h>

#include <array>
#include <cmath>
#include <optional>

namespace {

struct SceneObject {
    enum Shape { Cube, Sphere } shape;
    glm::vec3 position;
    glm::vec3 color;
    float yaw;
};

const std::array<SceneObject, 5> kObjects = {{
    {SceneObject::Cube, {0.0f, 0.5f, 0.0f}, {1.0f, 0.5f, 0.31f}, 20.0f},
    {SceneObject::Sphere, {-2.2f, 0.7f, -0.8f}, {0.3f, 0.6f, 1.0f}, 0.0f},
    {SceneObject::Cube, {2.0f, 0.5f, -1.2f}, {0.4f, 0.9f, 0.4f}, -35.0f},
    {SceneObject::Sphere, {1.6f, 0.5f, 1.6f}, {0.9f, 0.9f, 0.9f}, 0.0f},
    {SceneObject::Cube, {-1.5f, 0.5f, 2.0f}, {0.9f, 0.3f, 0.6f}, 60.0f},
}};

} // namespace

class Lab06 : public smmg::Application {
public:
    Lab06() : Application({.title = "Lab 6 - Lumina"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Lab;
        litShader = smmg::gl::Shader(Lab("shaders/lit.vert"), Lab("shaders/lit.frag"));
        lampShader = smmg::gl::Shader(Lab("shaders/lamp.vert"), Lab("shaders/lamp.frag"));
        cube.emplace(smmg::geometry::Box());
        sphere.emplace(smmg::geometry::Sphere(0.7f, 64, 32));
        floor.emplace(smmg::geometry::Grid(12.0f, 12.0f, 1, 1));
        clearColor = {0.05f, 0.05f, 0.07f};
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        // TODO (cerinta 4): daca orbitLamp, unghiul lampii creste cu lampSpeed radiani pe secunda.
        // TODO (cerinta 6): tasta F aprinde si stinge lanterna (spotOn).
    }

    // Cerinta 4: lampa se misca pe un cerc in planul XZ.
    glm::vec3 LampPosition() const
    {
        // TODO (cerinta 4): punctul de pe cercul de raza lampRadius din planul y = lampHeight,
        // la unghiul lampAngle.
        return {0.0f, lampHeight, lampRadius};
    }

    void OnRender() override
    {
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());
        const glm::vec3 lampPos = LampPosition();

        litShader.Use();
        litShader.Set("uView", view);
        litShader.Set("uProjection", projection);
        litShader.Set("uViewPos", camera.Position());
        litShader.Set("uKa", ka);
        litShader.Set("uKd", kd);
        litShader.Set("uKs", ks);
        litShader.Set("uShininess", shininess);
        litShader.Set("uBlinn", blinn);
        litShader.Set("uLightPos", lampPos);
        litShader.Set("uLightColor", lightColor);
        litShader.Set("uAttenuationOn", attenuationOn);
        litShader.Set("uAttenuation", attenuation);
        // Reflectorul pleaca din camera, in directia privirii. Unghiurile se trimit ca cosinusuri.
        litShader.Set("uSpotOn", spotOn);
        litShader.Set("uSpotPos", camera.Position());
        litShader.Set("uSpotDir", camera.Forward());
        litShader.Set("uSpotInner", std::cos(glm::radians(spotInner)));
        litShader.Set("uSpotOuter", std::cos(glm::radians(spotInner + spotSoftness)));
        litShader.Set("uSpotColor", glm::vec3(1.0f, 0.95f, 0.8f));

        litShader.Set("uObjectColor", glm::vec3(0.6f));
        SetModel(litShader, glm::mat4(1.0f));
        floor->Draw();

        for (const SceneObject& o : kObjects) {
            smmg::Transform t;
            t.position = o.position;
            t.SetEulerDegrees({0.0f, o.yaw, 0.0f});
            litShader.Set("uObjectColor", o.color);
            SetModel(litShader, t.Matrix());
            (o.shape == SceneObject::Cube ? *cube : *sphere).Draw();
        }

        // Lampa: un cub mic, desenat cu culoarea luminii.
        lampShader.Use();
        lampShader.Set("uView", view);
        lampShader.Set("uProjection", projection);
        lampShader.Set("uLightColor", lightColor);
        smmg::Transform t;
        t.position = lampPos;
        t.scale = glm::vec3(0.15f);
        lampShader.Set("uModel", t.Matrix());
        cube->Draw();
    }

    static void SetModel(const smmg::gl::Shader& shader, const glm::mat4& model)
    {
        shader.Set("uModel", model);
        // Normalele se transforma cu inversa transpusei, altfel o scalare neuniforma le-ar strica.
        shader.Set("uNormalMatrix", smmg::Transform::NormalMatrix(model));
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 6", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Click dreapta + mouse: rotire, WASD/QE: miscare, F: lanterna");
        ImGui::SeparatorText("1-3. Material");
        ImGui::SliderFloat("ka (ambientala)", &ka, 0.0f, 1.0f);
        ImGui::SliderFloat("kd (difuza)", &kd, 0.0f, 1.0f);
        ImGui::SliderFloat("ks (speculara)", &ks, 0.0f, 1.0f);
        ImGui::SliderFloat("Exponent", &shininess, 2.0f, 256.0f, "%.0f", ImGuiSliderFlags_Logarithmic);
        ImGui::Checkbox("Blinn-Phong (altfel Phong)", &blinn);
        ImGui::SeparatorText("4. Lampa");
        ImGui::ColorEdit3("Culoare", &lightColor.x);
        ImGui::Checkbox("Se roteste", &orbitLamp);
        ImGui::SliderFloat("Raza", &lampRadius, 0.5f, 5.0f);
        ImGui::SliderFloat("Inaltime", &lampHeight, 0.2f, 4.0f);
        ImGui::SliderFloat("Viteza", &lampSpeed, -3.0f, 3.0f);
        ImGui::SeparatorText("5. Atenuare");
        ImGui::Checkbox("Atenuare", &attenuationOn);
        ImGui::DragFloat3("c, l, q", &attenuation.x, 0.005f, 0.0f, 2.0f);
        ImGui::SeparatorText("6. Lanterna (reflector)");
        ImGui::Checkbox("Pornita", &spotOn);
        ImGui::SliderFloat("Unghi interior", &spotInner, 2.0f, 40.0f);
        ImGui::SliderFloat("Margine", &spotSoftness, 0.0f, 15.0f);
        ImGui::End();
    }

    smmg::gl::Shader litShader, lampShader;
    std::optional<smmg::Mesh> cube, sphere, floor;
    smmg::Camera camera{{0.0f, 3.0f, 7.0f}, -90.0f, -22.0f};
    smmg::CameraController controller{camera};

    float ka = 0.1f, kd = 0.9f, ks = 0.5f, shininess = 32.0f;
    bool blinn = true;
    glm::vec3 lightColor{1.0f};
    bool orbitLamp = true;
    float lampAngle = 0.0f, lampRadius = 2.5f, lampHeight = 1.6f, lampSpeed = 0.8f;
    bool attenuationOn = true;
    glm::vec3 attenuation{1.0f, 0.09f, 0.032f}; // raza utila de aproximativ 50 de unitati
    bool spotOn = false;
    float spotInner = 12.0f, spotSoftness = 5.0f;
};

int main()
{
    Lab06 app;
    return app.Run();
}
