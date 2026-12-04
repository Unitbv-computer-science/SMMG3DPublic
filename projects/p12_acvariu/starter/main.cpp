// Proiect 12 - Acvariu. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).
// Desenarea foloseste shader-ul de scena din kit (smmg::fx::SceneShader); pentru unduirea pestilor si
// leganarea plantelor veti scrie shadere proprii in folderul shaders/.

#include <smmg/smmg.h>

#include <optional>

class Aquarium : public smmg::Application {
public:
    Aquarium() : Application({.title = "Proiect 12 - Acvariu", .clearColor = {0.12f, 0.11f, 0.1f}}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        box.emplace(smmg::geometry::Box());
        // Un "peste" provizoriu. Corpul se poate construi cu smmg::geometry::Lathe (corp de rotatie).
        fish.emplace(smmg::geometry::Sphere(0.1f));

        // TODO (cerinta 3): cel putin 20 de pesti desenati cu instantiere (Mesh::DrawInstanced).
        // TODO (cerinta 4): plante (de exemplu geometry::Ribbon) si pietre.
        // TODO (cerinta 5): bule (smmg::fx::ParticleSystem).

        camera.SetPosition({0.0f, 1.2f, 4.2f});
        camera.LookAt({0.0f, 0.9f, 0.0f});
        camera.nearPlane = 0.02f;
        controller.moveSpeed = 1.5f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // TODO (cerinta 3): pestii inoata (pozitie si directie), corpul se unduieste in vertex shader.
    }

    void OnRender() override
    {
        scene->Begin(camera, AspectRatio(), sky);
        // Masa.
        scene->Draw(*box, glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, -0.45f, 0.0f}), {4.6f, 0.9f, 2.4f}),
                    {.color = {0.35f, 0.22f, 0.12f, 1.0f}});
        scene->Draw(*fish, glm::translate(glm::mat4(1.0f), {0.0f, 1.0f, 0.0f}), {.color = {1.0f, 0.5f, 0.1f, 1.0f}});

        // TODO (cerinta 2): apa cu ceata albastra in interior.
        // TODO (cerinta 1): sticla transparenta (desenata ultima, cu blending, fara scriere in depth buffer).
        scene->Draw(*box, glm::scale(glm::translate(glm::mat4(1.0f), {0.0f, 1.0f, 0.0f}), {4.0f, 2.0f, 2.0f}),
                    {.color = {0.7f, 0.85f, 0.9f, 1.0f}});
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> box, fish;
    smmg::fx::SkyState sky;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Aquarium app;
    return app.Run();
}
