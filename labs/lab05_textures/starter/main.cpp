// Laborator 5 - Texturi si amestec
//
// Codul de baza deseneaza un dreptunghi, o piramida si un cub colorate dupa normala. Rezolvati
// cerintele marcate cu TODO (aici si in shaders/textured.frag). Cerintele sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera, WASD/QE misca camera.

#include <smmg/smmg.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>

namespace {

// Cerinta 1: un dreptunghi cu coordonate de textura si culori in colturi.
smmg::MeshData TexturedQuad()
{
    smmg::MeshData data;
    const std::array<glm::vec2, 4> corners = {{{-0.5f, -0.5f}, {0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, 0.5f}}};
    const std::array<glm::vec4, 4> colors = {{{1, 0, 0, 1}, {0, 1, 0, 1}, {0, 0, 1, 1}, {1, 1, 0, 1}}};
    for (int i = 0; i < 4; ++i) {
        smmg::Vertex v;
        v.position = glm::vec3(corners[i], 0.0f);
        v.normal = {0.0f, 0.0f, 1.0f};
        // TODO (cerinta 1): coordonatele de textura, de la (0, 0) in coltul stanga-jos la (1, 1).
        v.color = colors[i];
        data.vertices.push_back(v);
    }
    data.indices = {0, 1, 2, 2, 3, 0};
    return data;
}

// TODO (cerinta 4): piramida cu baza patrata (varful la (0, 0.5, 0), baza la y = -0.5, latura 1).
// Fiecare fata are varfurile ei, cu coordonate de textura proprii: pe o fata laterala (0, 0), (1, 0) la
// baza si (0.5, 1) in varf. Dupa ce adaugati varfurile si indicii, apelati data.ComputeNormals().
smmg::MeshData TexturedPyramid()
{
    smmg::MeshData data;
    return data;
}

} // namespace

class Lab05 : public smmg::Application {
public:
    Lab05() : Application({.title = "Lab 5 - Texturi"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Resource;
        shader = smmg::gl::Shader(smmg::paths::Lab("shaders/textured.vert"), smmg::paths::Lab("shaders/textured.frag"));

        // Aceleasi imagini, incarcate o data ca date liniare si o data ca sRGB (cerinta 6).
        // TODO (cerinta 1): incarcati "textures/bricks.png" in 'bricks' si (cerinta 2) "textures/stones.png"
        // in 'stones' (smmg::gl::Texture2D, cu Resource(...) pentru cale).
        // TODO (cerinta 6): aceleasi imagini in bricksSrgb si stonesSrgb, cu
        // smmg::gl::TextureOptions{.srgb = true}.
        // Pana atunci, textura alba de 1 pixel tine locul tuturor.
        for (auto* t : {&bricks, &stones, &bricksSrgb, &stonesSrgb}) {
            t->emplace(Resource("textures/white.png"));
        }

        quad.emplace(TexturedQuad());
        pyramid.emplace(TexturedPyramid());
        // TODO (cerinta 5): cubul - smmg::geometry::Box() are deja coordonate de textura pe fiecare fata.

        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        // TODO (cerinta 2): cat timp I / O sunt apasate, mixFactor creste / scade (o unitate pe secunda),
        // ramanand intre 0 si 1.
        if (rotate) {
            angle += deltaTime * 30.0f;
        }
    }

    void OnRender() override
    {
        // Bonus: modul de repetare si filtrarea se aplica tuturor texturilor.
        for (const smmg::gl::Texture2D* t : {&*bricks, &*stones, &*bricksSrgb, &*stonesSrgb}) {
            t->SetWrap(kWrapModes[wrap], kWrapModes[wrap]);
            t->SetFilter(kMinFilters[filter], filter == 0 ? GL_NEAREST : GL_LINEAR);
        }

        // Cerinta 1: doua unitati de textura, fiecare legata la alt sampler din shader.
        (srgb ? *bricksSrgb : *bricks).Bind(0);
        (srgb ? *stonesSrgb : *stones).Bind(1);

        shader.Use();
        shader.Set("uView", camera.ViewMatrix());
        shader.Set("uProjection", camera.ProjectionMatrix(AspectRatio()));
        shader.Set("uTexture1", 0);
        shader.Set("uTexture2", 1);
        shader.Set("uMix", mixFactor);
        shader.Set("uUseVertexColor", vertexColor);
        shader.Set("uGammaCorrect", srgb);
        shader.Set("uTiling", glm::vec2(tiling));

        Draw(*quad, {-1.8f, 0.0f, 0.0f}, 0.0f);
        Draw(*pyramid, {0.0f, 0.0f, 0.0f}, angle);
        if (cube) {
            Draw(*cube, {1.8f, 0.0f, 0.0f}, -angle);
        }
    }

    void Draw(const smmg::Mesh& mesh, const glm::vec3& position, float yaw)
    {
        smmg::Transform t;
        t.position = position;
        t.SetEulerDegrees({15.0f, yaw, 0.0f});
        const glm::mat4 model = t.Matrix();
        shader.Set("uModel", model);
        shader.Set("uNormalMatrix", smmg::Transform::NormalMatrix(model));
        mesh.Draw();
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 5", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("I / O: amestec, click dreapta + mouse: rotire, WASD: miscare");
        ImGui::SliderFloat("2. Amestec", &mixFactor, 0.0f, 1.0f);
        ImGui::Checkbox("3. Culoarea varfurilor", &vertexColor);
        ImGui::Checkbox("6. sRGB si corectie gamma", &srgb);
        ImGui::Checkbox("Rotatie", &rotate);
        ImGui::SeparatorText("Bonus: repetare si filtrare");
        ImGui::SliderFloat("Repetari", &tiling, 0.5f, 4.0f);
        ImGui::Combo("Wrap", &wrap, "GL_REPEAT\0GL_MIRRORED_REPEAT\0GL_CLAMP_TO_EDGE\0");
        ImGui::Combo("Filtrare", &filter, "GL_NEAREST\0GL_LINEAR\0GL_LINEAR_MIPMAP_LINEAR\0");
        ImGui::End();
    }

    smmg::gl::Shader shader;
    std::optional<smmg::gl::Texture2D> bricks, stones, bricksSrgb, stonesSrgb;
    std::optional<smmg::Mesh> quad, pyramid, cube;
    smmg::Camera camera{{0.0f, 0.6f, 4.0f}, -90.0f, -8.0f};
    smmg::CameraController controller{camera};
    float mixFactor = 0.3f;
    bool vertexColor = false;
    bool srgb = true;
    bool rotate = true;
    float angle = 0.0f;
    float tiling = 1.0f;
    int wrap = 0;
    int filter = 2;
    static constexpr std::array<GLenum, 3> kWrapModes = {GL_REPEAT, GL_MIRRORED_REPEAT, GL_CLAMP_TO_EDGE};
    static constexpr std::array<GLenum, 3> kMinFilters = {GL_NEAREST, GL_LINEAR, GL_LINEAR_MIPMAP_LINEAR};
};

int main()
{
    Lab05 app;
    return app.Run();
}
