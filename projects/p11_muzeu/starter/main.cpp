// Proiect 11 - Muzeul. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>
#include <vector>

class Museum : public smmg::Application {
public:
    Museum() : Application({.title = "Proiect 11 - Muzeul"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        floorMesh.emplace(smmg::geometry::Grid(60.0f, 20.0f, 1, 1));
        // TODO (cerinta 1): peretii celor 3 sali, cu usi intre ele. Pastrati si cutiile lor (smmg::AABB) pentru coliziuni.
        // TODO (cerinta 2): exponatele pe socluri si vitrinele transparente.
        camera.SetPosition({-28.0f, 1.7f, 0.0f});
        camera.LookAt({0.0f, 1.7f, 0.0f});
        camera.nearPlane = 0.05f;
        camera.farPlane = 200.0f;
        controller.moveSpeed = 3.5f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 3): camera la inaltimea ochilor si coliziunea cu peretii (smmg::PushOut).
    }

    void OnRender() override
    {
        glClearColor(0.05f, 0.05f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        smmg::fx::SkyState light;
        light.ambient = glm::vec3(0.3f);
        scene->Begin(camera, AspectRatio(), light);
        scene->Draw(*floorMesh, glm::mat4(1.0f), {.color = {0.8f, 0.78f, 0.75f, 1.0f}});
        // TODO (cerinta 4): spoturi pe exponate (shader propriu, de exemplu pornind de la cel din laboratorul 6).
        // TODO (cerinta 2): vitrinele la final, cu blending, sortate de la spate la fata.
    }

    void OnGui() override
    {
        // TODO (cerinta 5): eticheta fiecarui exponat (smmg::hud::Label).
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> floorMesh;
    std::vector<smmg::AABB> walls;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Museum app;
    return app.Run();
}
