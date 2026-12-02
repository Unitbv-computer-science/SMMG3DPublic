// Laborator 1 - Primul triunghi cu shadere
//
// Codul de baza deseneaza un triunghi alb. Rezolvati cerintele marcate cu TODO.
// Cerintele complete sunt in README.md din acest folder.
//
// Taste: Esc iese din aplicatie, F5 reincarca shaderele (nu e nevoie de recompilare
// cand modificati doar fisierele din folderul shaders).

#include <smmg/smmg.h>

#include <array>

namespace {

// TODO (cerinta 1): adaugati culoarea in structura varfului (glm::vec3 color).
struct ColoredVertex {
    glm::vec3 position;
};

} // namespace

class Lab01 : public smmg::Application {
public:
    Lab01() : Application({.title = "Lab 1 - Primul triunghi"}) {}

private:
    void OnInit() override
    {
        shader = smmg::gl::Shader(smmg::paths::Lab("shaders/color.vert"), smmg::paths::Lab("shaders/color.frag"));

        // TODO (cerinta 1): dati varfurilor culorile rosu, verde si albastru.
        const std::array<ColoredVertex, 3> triangle = {{
            {{-0.5f, -0.5f, 0.0f}},
            {{0.5f, -0.5f, 0.0f}},
            {{0.0f, 0.5f, 0.0f}},
        }};

        // 1. Vertex Array Object: retine configuratia atributelor.
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);

        // 2. Vertex Buffer Object: copiaza varfurile in memoria placii video.
        glGenBuffers(1, &vbo);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle.data(), GL_STATIC_DRAW);

        // 3. Atributul 0 = pozitia: 3 float-uri, la offset-ul campului 'position'.
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ColoredVertex),
                              reinterpret_cast<void*>(offsetof(ColoredVertex, position)));

        // TODO (cerinta 1): descrieti atributul 1 = culoarea.

        glBindVertexArray(0);

        // TODO (cerinta 3): creati inca un VAO/VBO pentru trei puncte verzi coliniare
        //                   si activati glEnable(GL_PROGRAM_POINT_SIZE).
        // TODO (cerinta 4): creati inca un VAO/VBO pentru un X format din 5 puncte verzi.
        // TODO (cerinta 5): creati inca un VAO/VBO pentru clepsidra (doua triunghiuri).
    }

    void OnShutdown() override
    {
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
    }

    void OnRender() override
    {
        shader.Use();
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // TODO (cerintele 3-5): desenati geometria aleasa in fereastra ImGui.
        //   Punctele se deseneaza cu glDrawArrays(GL_POINTS, 0, numarPuncte).
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 1", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        // TODO (cerinta 2): un ImGui::ColorEdit3 care modifica 'clearColor' (culoarea de fundal).
        // TODO (cerintele 3-5): butoane ImGui::RadioButton pentru alegerea scenei.
        ImGui::Text("Rezolvati cerintele din README.md");
        ImGui::End();
    }

    smmg::gl::Shader shader;
    GLuint vao = 0;
    GLuint vbo = 0;
};

int main()
{
    Lab01 app;
    return app.Run();
}
