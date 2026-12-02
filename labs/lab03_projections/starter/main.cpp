// Laborator 3 - Proiectii, indexarea primitivelor, cub, wireframe
//
// Codul de baza are datele piramidei si interfata, dar nu deseneaza nimic. Rezolvati cerintele
// marcate cu TODO. Cerintele complete sunt in README.md.
//
// Taste: Esc iese din aplicatie, F5 reincarca shaderele.

#include <smmg/smmg.h>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <array>
#include <cstdint>

namespace {

struct ColoredVertex {
    glm::vec3 position;
    glm::vec3 color;
};

// Piramida cu baza patrata: 5 varfuri, 6 triunghiuri (4 laterale + 2 pentru baza).
const std::array<ColoredVertex, 5> kPyramidVertices = {{
    {{-0.5f, -0.4f, 0.5f}, {1.0f, 0.0f, 0.0f}},
    {{0.5f, -0.4f, 0.5f}, {0.0f, 1.0f, 0.0f}},
    {{0.5f, -0.4f, -0.5f}, {0.0f, 0.0f, 1.0f}},
    {{-0.5f, -0.4f, -0.5f}, {1.0f, 1.0f, 0.0f}},
    {{0.0f, 0.6f, 0.0f}, {1.0f, 1.0f, 1.0f}},
}};
const std::array<std::uint32_t, 18> kPyramidIndices = {0, 1, 4, 1, 2, 4, 2, 3, 4, 3, 0, 4, 0, 3, 2, 0, 2, 1};

// TODO (cerinta 5): cubul - 8 varfuri colorate (kCubeVertices) si 36 de indici (kCubeIndices),
// cate doua triunghiuri pe fata, in sens trigonometric privite din exterior.

struct IndexedGeometry {
    GLuint vao = 0, vbo = 0, ebo = 0;
    GLsizei indexCount = 0;
};

} // namespace

class Lab03 : public smmg::Application {
public:
    Lab03() : Application({.title = "Lab 3 - Proiectii si indexare"}) {}

private:
    void OnInit() override
    {
        shader = smmg::gl::Shader(smmg::paths::Lab("shaders/mvp.vert"), smmg::paths::Lab("shaders/color.frag"));
        pyramid = CreateIndexed(kPyramidVertices.data(), kPyramidVertices.size(), kPyramidIndices.data(),
                                kPyramidIndices.size());
        // TODO (cerinta 5): creati si geometria cubului.
        glEnable(GL_DEPTH_TEST);
    }

    void OnShutdown() override
    {
        for (IndexedGeometry* g : {&pyramid, &cube}) {
            glDeleteBuffers(1, &g->vbo);
            glDeleteBuffers(1, &g->ebo);
            glDeleteVertexArrays(1, &g->vao);
        }
    }

    // Cerinta 1: VAO + VBO + EBO. Index buffer-ul ramane legat de VAO.
    static IndexedGeometry CreateIndexed(const ColoredVertex* vertices, std::size_t vertexCount,
                                         const std::uint32_t* indices, std::size_t indexCount)
    {
        IndexedGeometry g;
        g.indexCount = static_cast<GLsizei>(indexCount);
        // TODO (cerinta 1): creati VAO-ul, VBO-ul cu varfurile si EBO-ul (GL_ELEMENT_ARRAY_BUFFER) cu
        // indicii, apoi descrieti atributele 0 (pozitia) si 1 (culoarea), ca in laboratorul 1.
        // EBO-ul se leaga cat timp VAO-ul este legat, ca sa ramana memorat in el.
        (void)vertices;
        (void)vertexCount;
        (void)indices;
        return g;
    }

    // Cerinta 3: matricea de proiectie, ortografica sau perspectiva.
    glm::mat4 ProjectionMatrix(bool orthographic) const
    {
        // TODO (cerinta 3): glm::ortho(stanga, dreapta, jos, sus, aproape, departe) cand orthographic este
        // true (latimea = inaltimea * AspectRatio()), altfel glm::perspective(glm::radians(fieldOfView),
        // AspectRatio(), aproape, departe).
        (void)orthographic;
        return glm::mat4(1.0f);
    }

    void OnUpdate(float deltaTime) override
    {
        // TODO (cerinta 2): tasta W trece la wireframe, tasta S la solid (GetInput().WasKeyPressed).
        // TODO (cerinta 3): tasta P comuta intre proiectia ortografica si perspectiva.
        // TODO (cerinta 4): cat timp I / D sunt tinute apasate, fieldOfView creste / scade
        // (de exemplu 30 de grade pe secunda), intre 10 si 120 de grade.
        angle += deltaTime * 40.0f;
    }

    void OnRender() override
    {
        // TODO (cerinta 2): glPolygonMode(GL_FRONT_AND_BACK, GL_LINE sau GL_FILL) dupa 'wireframe'.

        glm::mat4 model(1.0f);
        model = glm::rotate(model, glm::radians(20.0f), {1.0f, 0.0f, 0.0f});
        model = glm::rotate(model, glm::radians(angle), {0.0f, 1.0f, 0.0f});
        const glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 0.5f, 3.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

        shader.Use();
        shader.Set("uModel", model);
        shader.Set("uView", view);
        shader.Set("uProjection", ProjectionMatrix(orthographic));

        const IndexedGeometry& g = showCube ? cube : pyramid;
        // TODO (cerinta 1): legati VAO-ul si desenati cu glDrawElements(GL_TRIANGLES, ...).
        (void)g;
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 3", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("W: wireframe, S: solid, P: ortografic/perspectiva, I/D: FOV");
        ImGui::Checkbox("2. Wireframe", &wireframe);
        ImGui::Checkbox("3. Proiectie ortografica", &orthographic);
        ImGui::SliderFloat("4. FOV (grade)", &fieldOfView, 10.0f, 120.0f);
        ImGui::Checkbox("5. Cub", &showCube);
        ImGui::End();
    }

    smmg::gl::Shader shader;
    IndexedGeometry pyramid, cube;
    bool wireframe = false;
    bool orthographic = false;
    bool showCube = false;
    float fieldOfView = 45.0f;
    float angle = 0.0f;
};

int main()
{
    Lab03 app;
    return app.Run();
}
