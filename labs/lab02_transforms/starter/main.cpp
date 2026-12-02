// Laborator 2 - Transformari cu variabile uniforme
//
// Codul de baza deseneaza triunghiul RGB din laboratorul 1, nemiscat. Rezolvati cerintele
// marcate cu TODO (aici si in shaders/transform.vert). Cerintele complete sunt in README.md.
//
// Taste: Esc iese din aplicatie, F5 reincarca shaderele.

#include <smmg/smmg.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <optional>

namespace {

enum Mode { Static, MoveX, MoveY, Circle, RotateZ, Scale, Combined };

// Triunghiul RGB din laboratorul 1, ca MeshData (culoarea este atributul 4).
smmg::MeshData Triangle()
{
    smmg::MeshData data;
    data.vertices.resize(3);
    data.vertices[0].position = {-0.25f, -0.2f, 0.0f};
    data.vertices[1].position = {0.25f, -0.2f, 0.0f};
    data.vertices[2].position = {0.0f, 0.3f, 0.0f};
    data.vertices[0].color = {1.0f, 0.0f, 0.0f, 1.0f};
    data.vertices[1].color = {0.0f, 1.0f, 0.0f, 1.0f};
    data.vertices[2].color = {0.0f, 0.0f, 1.0f, 1.0f};
    data.indices = {0, 1, 2};
    return data;
}

} // namespace

class Lab02 : public smmg::Application {
public:
    Lab02() : Application({.title = "Lab 2 - Transformari"}) {}

private:
    void OnInit() override
    {
        shader = smmg::gl::Shader(smmg::paths::Lab("shaders/transform.vert"), smmg::paths::Lab("shaders/color.frag"));
        triangle.emplace(Triangle());

        // TODO (cerinta 5): calculati centrul de greutate al triunghiului (media celor 3 varfuri).

        // TODO (cerinta 1): cereti locatia variabilei uniforme "uModel" cu glGetUniformLocation
        // si pastrati-o in modelLocation.
    }

    void OnUpdate(float deltaTime) override
    {
        if (animate) {
            t += deltaTime * speed;
        }
    }

    // Intoarce matricea de transformare pentru modul ales in ImGui, la momentul t.
    // Functii GLM utile: glm::translate, glm::rotate (unghi in radiani), glm::scale, std::sin, std::cos.
    glm::mat4 ModelMatrix() const
    {
        const glm::mat4 identity(1.0f);
        switch (mode) {
        case MoveX:
            // TODO (cerinta 2): translatie pe OX, de la stanga la dreapta si inapoi (amplitude * sin(t)).
            return identity;
        case MoveY:
            // TODO (cerinta 3): translatie pe OY, de jos in sus si inapoi.
            return identity;
        case Circle:
            // TODO (cerinta 4): translatie pe OX si OY astfel incat centrul de greutate sa se miste
            // pe un cerc de raza 'amplitude', in sensul acelor de ceasornic sau invers ('clockwise').
            return identity;
        case RotateZ:
            // TODO (cerinta 5): rotatie in jurul axei OZ, in jurul centrului de greutate.
            return identity;
        case Scale:
            // TODO (cerinta 6): scalare pe OX si OY fata de centrul de greutate
            // (factorul pe Y inmultit cu scaleYRatio).
            return identity;
        case Combined:
            // Bonus: triunghiul merge pe cerc si se roteste in acelasi timp in jurul lui insusi.
            return identity;
        default:
            return identity;
        }
    }

    void OnRender() override
    {
        shader.Use();
        const glm::mat4 model = ModelMatrix();
        // TODO (cerinta 1): trimiteti matricea in shader cu glUniformMatrix4fv(modelLocation, ...).
        (void)model;
        triangle->Draw();
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 2", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::RadioButton("Static", &mode, Static);
        ImGui::RadioButton("2. Translatie pe OX", &mode, MoveX);
        ImGui::RadioButton("3. Translatie pe OY", &mode, MoveY);
        ImGui::RadioButton("4. Cerc", &mode, Circle);
        ImGui::SameLine();
        ImGui::Checkbox("in sensul acelor de ceasornic", &clockwise);
        ImGui::RadioButton("5. Rotatie in jurul OZ", &mode, RotateZ);
        ImGui::RadioButton("6. Scalare", &mode, Scale);
        ImGui::RadioButton("Bonus: cerc + rotatie", &mode, Combined);
        ImGui::Separator();
        ImGui::Checkbox("Animatie", &animate);
        ImGui::SliderFloat("Viteza", &speed, 0.1f, 5.0f);
        ImGui::SliderFloat("Amplitudine", &amplitude, 0.1f, 0.7f);
        ImGui::SliderFloat("Raport scalare Y/X", &scaleYRatio, 0.2f, 2.0f);
        ImGui::End();
    }

    smmg::gl::Shader shader;
    std::optional<smmg::Mesh> triangle;
    GLint modelLocation = -1;
    glm::vec3 centroid{0.0f};
    int mode = Static;
    bool clockwise = true;
    bool animate = true;
    float speed = 1.5f;
    float amplitude = 0.5f;
    float scaleYRatio = 1.0f;
    float t = 0.0f;
};

int main()
{
    Lab02 app;
    return app.Run();
}
