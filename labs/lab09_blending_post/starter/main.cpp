// Laborator 9 - Stencil, blending, post-procesare
//
// Codul de baza deseneaza podeaua, doua cuburi, un smoc de iarba si ferestrele, fara transparenta.
// Rezolvati cerintele marcate cu TODO (aici si in shaders/textured.frag, shaders/post.frag).
// Cerintele complete sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera, WASD/QE misca camera.

#include <smmg/smmg.h>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <vector>

namespace {

// Un smoc de iarba: doua dreptunghiuri verticale incrucisate, cu baza la y = 0.
smmg::MeshData GrassTuft()
{
    smmg::MeshData data;
    for (int k = 0; k < 2; ++k) {
        const glm::vec3 axis = k == 0 ? glm::vec3(1, 0, 0) : glm::vec3(0, 0, 1);
        const std::uint32_t base = static_cast<std::uint32_t>(data.vertices.size());
        const std::array<glm::vec2, 4> c = {{{0, 0}, {1, 0}, {1, 1}, {0, 1}}};
        for (const glm::vec2& uv : c) {
            smmg::Vertex v;
            v.position = axis * (uv.x - 0.5f) * 0.5f + glm::vec3(0.0f, uv.y * 0.5f, 0.0f);
            v.texCoords = uv;
            data.vertices.push_back(v);
        }
        data.indices.insert(data.indices.end(), {base, base + 1, base + 2, base + 2, base + 3, base});
    }
    return data;
}

const std::array<glm::vec3, 5> kWindows = {{
    {-1.5f, 0.5f, -0.48f}, {1.5f, 0.5f, 0.51f}, {0.0f, 0.5f, 0.7f}, {-0.3f, 0.5f, -2.3f}, {0.5f, 0.5f, -0.6f},
}};
const std::array<glm::vec3, 2> kCubes = {{{-1.0f, 0.5f, -1.0f}, {2.0f, 0.5f, 0.0f}}};

} // namespace

class Lab09 : public smmg::Application {
public:
    Lab09() : Application({.title = "Lab 9 - Stencil, blending, post-procesare"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Lab;
        using smmg::paths::Resource;
        textured = smmg::gl::Shader(Lab("shaders/textured.vert"), Lab("shaders/textured.frag"));
        outline = smmg::gl::Shader(Lab("shaders/textured.vert"), Lab("shaders/outline.frag"));
        post = smmg::gl::Shader(Lab("shaders/post.vert"), Lab("shaders/post.frag"));

        floorTexture.emplace(Resource("textures/stones.png"));
        cubeTexture.emplace(Resource("textures/container.jpg"));
        grassTexture.emplace(Resource("textures/grass.png"));
        windowTexture.emplace(Resource("textures/window.png"));
        // Fara CLAMP_TO_EDGE, marginea de sus a ierbii ia culoare de la marginea de jos (repetare).
        grassTexture->SetWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
        windowTexture->SetWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);

        floor.emplace(smmg::geometry::Grid(10.0f, 10.0f, 1, 1));
        cube.emplace(smmg::geometry::Box());
        grass.emplace(GrassTuft());
        quad.emplace(smmg::geometry::Quad());

        // TODO (cerinta 1): o retea de 10 x 10 smocuri de iarba pe toata podeaua (10 x 10 metri).
        grassPositions.push_back({0.0f, 0.0f, 1.5f});

        CreateFramebuffer(Width(), Height());
        glEnable(GL_DEPTH_TEST);
    }

    // TODO (cerinta 4): sceneFbo.emplace(latime, inaltime, smmg::gl::Framebuffer::Kind::ColorDepthStencil).
    // Framebuffer-ul are nevoie si de stencil, altfel conturul (cerinta 3) dispare.
    void CreateFramebuffer(int width, int height)
    {
        (void)width;
        (void)height;
    }

    void OnResize(int width, int height) override { CreateFramebuffer(width, height); }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        if (GetInput().WasKeyPressed(GLFW_KEY_1)) selected = 0;
        if (GetInput().WasKeyPressed(GLFW_KEY_2)) selected = 1;
        if (GetInput().WasKeyPressed(GLFW_KEY_0)) selected = -1;
        time += deltaTime;
    }

    void OnRender() override
    {
        const bool usePost = postProcessing && sceneFbo.has_value();
        // TODO (cerinta 4): cand usePost, scena se deseneaza in sceneFbo (Bind()).
        glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
        DrawScene();

        if (usePost) {
            // TODO (cerinta 4): reveniti la fereastra (smmg::gl::Framebuffer::BindDefault), opriti testul
            // de adancime si desenati 'quad' cu shaderul 'post', cu textura sceneFbo->Color() pe unitatea 0.
            // Trimiteti si uEffect, uVignette.
        }
    }

    void DrawScene()
    {
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());
        for (const smmg::gl::Shader* s : {&textured, &outline}) {
            s->Use();
            s->Set("uView", view);
            s->Set("uProjection", projection);
        }
        textured.Use();
        textured.Set("uTexture", 0);
        textured.Set("uAlphaTest", false);

        floorTexture->Bind(0);
        textured.Set("uTiling", glm::vec2(4.0f));
        textured.Set("uModel", glm::mat4(1.0f));
        floor->Draw();

        cubeTexture->Bind(0);
        textured.Set("uTiling", glm::vec2(1.0f));
        for (int i = 0; i < static_cast<int>(kCubes.size()); ++i) {
            textured.Set("uModel", glm::translate(glm::mat4(1.0f), kCubes[i]));
            cube->Draw();
        }

        // TODO (cerinta 3): conturul cubului 'selected' (daca selected >= 0), cu stencil buffer:
        //  - glEnable(GL_STENCIL_TEST); podeaua si celalalt cub nu scriu in stencil (glStencilMask(0x00));
        //  - cubul selectat scrie 1 (glStencilFunc(GL_ALWAYS, 1, 0xFF), glStencilOp(GL_KEEP, GL_KEEP,
        //    GL_REPLACE), glStencilMask(0xFF));
        //  - apoi acelasi cub, marit cu outlineWidth, desenat cu shaderul 'outline' doar unde stencil != 1
        //    (glStencilFunc(GL_NOTEQUAL, 1, 0xFF)), cu testul de adancime oprit;
        //  - la final refaceti starea: glStencilMask(0xFF), glDisable(GL_STENCIL_TEST).

        // Iarba: cu alpha test (cerinta 1) este opaca sau lipseste, deci nu trebuie sortata.
        textured.Use();
        textured.Set("uAlphaTest", alphaTest);
        grassTexture->Bind(0);
        for (const glm::vec3& p : grassPositions) {
            textured.Set("uModel", glm::translate(glm::mat4(1.0f), p));
            grass->Draw();
        }
        textured.Set("uAlphaTest", false);

        // TODO (cerinta 2): ferestrele sunt semi-transparente: activati blending-ul (GL_BLEND,
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)) cand 'blending' este bifat si, cand
        // 'sortWindows' este bifat, desenati-le de la cea mai indepartata la cea mai apropiata de camera
        // (std::sort dupa distanta). Dezactivati blending-ul la final.
        std::vector<glm::vec3> windows(kWindows.begin(), kWindows.end());
        windowTexture->Bind(0);
        for (const glm::vec3& p : windows) {
            textured.Set("uModel", glm::scale(glm::translate(glm::mat4(1.0f), p), glm::vec3(0.5f)));
            quad->Draw();
        }
        glDisable(GL_BLEND);
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 9", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Click dreapta + mouse: rotire, WASD/QE: miscare");
        ImGui::Checkbox("1. Alpha test (iarba)", &alphaTest);
        ImGui::Checkbox("2. Blending", &blending);
        ImGui::SameLine();
        ImGui::Checkbox("Sortare ferestre", &sortWindows);
        ImGui::SeparatorText("3. Contur (tastele 1, 2, 0)");
        ImGui::RadioButton("Niciunul", &selected, -1);
        ImGui::SameLine();
        ImGui::RadioButton("Cubul 1", &selected, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Cubul 2", &selected, 1);
        ImGui::SliderFloat("Grosime", &outlineWidth, 0.01f, 0.2f);
        ImGui::SeparatorText("4-5. Post-procesare");
        ImGui::Checkbox("Framebuffer", &postProcessing);
        ImGui::Combo("Efect", &effect, "Niciunul\0Inversare\0Tonuri de gri\0Accentuare\0Blur\0Contur (Laplace)\0");
        ImGui::Checkbox("Vigneta", &vignette);
        ImGui::End();
    }

    smmg::gl::Shader textured, outline, post;
    std::optional<smmg::gl::Texture2D> floorTexture, cubeTexture, grassTexture, windowTexture;
    std::optional<smmg::Mesh> floor, cube, grass, quad;
    std::optional<smmg::gl::Framebuffer> sceneFbo;
    std::vector<glm::vec3> grassPositions;
    smmg::Camera camera{{0.0f, 2.0f, 5.0f}, -90.0f, -18.0f};
    smmg::CameraController controller{camera};

    bool alphaTest = true;
    bool blending = true;
    bool sortWindows = true;
    int selected = 0;
    float outlineWidth = 0.06f;
    bool postProcessing = true; // fara efect pana la cerinta 4
    int effect = 0;
    bool vignette = true;
    float time = 0.0f;
};

int main()
{
    Lab09 app;
    return app.Run();
}
