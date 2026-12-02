// Demonstratie a engine-ului: camera, mesh-uri generate, texturi, Blinn-Phong, skybox.
// Serveste si ca test rapid ca engine-ul functioneaza pe un calculator nou.

#include <smmg/smmg.h>

#include <memory>
#include <optional>

class EngineDemo : public smmg::Application {
public:
    EngineDemo() : Application({.title = "SMMG3D - demo engine"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Resource;

        lit = smmg::gl::Shader(Resource("shaders/blinn_phong.vert"), Resource("shaders/blinn_phong.frag"));
        sky = smmg::gl::Shader(Resource("shaders/skybox.vert"), Resource("shaders/skybox.frag"));

        box.emplace(smmg::geometry::Box());
        sphere.emplace(smmg::geometry::Sphere(0.6f, 48, 24));
        floor.emplace(smmg::geometry::Grid(20.0f, 20.0f, 1, 1));
        skyCube.emplace(smmg::geometry::SkyboxCube());

        crate.emplace(Resource("textures/container.jpg"));
        wood.emplace(Resource("textures/wood.png"));
        skybox.emplace(std::array<std::string, 6>{
            Resource("textures/skybox/right.jpg"), Resource("textures/skybox/left.jpg"),
            Resource("textures/skybox/top.jpg"),   Resource("textures/skybox/bottom.jpg"),
            Resource("textures/skybox/front.jpg"), Resource("textures/skybox/back.jpg")});

        camera.SetPosition({0.0f, 1.5f, 5.0f});
        camera.LookAt({0.0f, 0.5f, 0.0f});
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
    }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        angle += deltaTime * rotationSpeed;
    }

    void OnRender() override
    {
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());

        lit.Use();
        lit.Set("uView", view);
        lit.Set("uProjection", projection);
        lit.Set("uViewPos", camera.Position());
        lit.Set("uDiffuseMap", 0);

        DrawLit(*floor, *wood, glm::mat4(1.0f), glm::vec2(8.0f));

        smmg::Transform t;
        t.position = {-1.0f, 0.5f, 0.0f};
        t.SetEulerDegrees({0.0f, angle, 0.0f});
        DrawLit(*box, *crate, t.Matrix(), glm::vec2(1.0f));

        t.position = {1.0f, 0.6f, 0.0f};
        DrawLit(*sphere, *crate, t.Matrix(), glm::vec2(2.0f, 1.0f));

        // Skybox-ul se deseneaza ultimul, cu adancimea 1.0 si testul GL_LEQUAL.
        glDepthFunc(GL_LEQUAL);
        glDisable(GL_CULL_FACE);
        sky.Use();
        sky.Set("uView", glm::mat4(glm::mat3(view)));
        sky.Set("uProjection", projection);
        sky.Set("uSkybox", 0);
        skybox->Bind(0);
        skyCube->Draw();
        glEnable(GL_CULL_FACE);
        glDepthFunc(GL_LESS);
    }

    void OnGui() override
    {
        ImGui::Begin("Demo engine", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Click dreapta + mouse: rotire, WASD/QE: miscare, R: reset");
        ImGui::SliderFloat("Viteza rotatie", &rotationSpeed, 0.0f, 180.0f);
        ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
        ImGui::End();
    }

    void DrawLit(const smmg::Mesh& mesh, const smmg::gl::Texture2D& texture, const glm::mat4& model,
                 glm::vec2 tiling)
    {
        lit.Set("uModel", model);
        lit.Set("uNormalMatrix", smmg::Transform::NormalMatrix(model));
        lit.Set("uTiling", tiling);
        texture.Bind(0);
        mesh.Draw();
    }

    smmg::gl::Shader lit;
    smmg::gl::Shader sky;
    std::optional<smmg::Mesh> box, sphere, floor, skyCube;
    std::optional<smmg::gl::Texture2D> crate, wood;
    std::optional<smmg::gl::Cubemap> skybox;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
    float angle = 0.0f;
    float rotationSpeed = 30.0f;
};

int main()
{
    EngineDemo app;
    return app.Run();
}
