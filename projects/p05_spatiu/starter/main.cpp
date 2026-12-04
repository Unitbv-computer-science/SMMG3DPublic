// Proiect 5 - Batalie in spatiu. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class Space : public smmg::Application {
public:
    Space() : Application({.title = "Proiect 5 - Batalie in spatiu"}) {}

private:
    void OnInit() override
    {
        scene.emplace();
        // Cerul fara atmosfera: doar stele (SkyRenderer le deseneaza cand starVisibility = 1).
        sky.sunDirection = sky.lightDirection = glm::normalize(glm::vec3(0.8f, 0.25f, -0.55f));
        sky.zenithColor = sky.horizonColor = sky.fogColor = glm::vec3(0.0f);
        sky.ambient = glm::vec3(0.05f);
        sky.starVisibility = 1.0f;
        sky.night = 1.0f;
        // TODO (cerinta 1): o planeta si soarele.
        // TODO (cerinta 2): nava jucatorului (cu parti mobile) si nava mare.
        placeholder.emplace(smmg::geometry::Box(4.0f, 1.0f, 10.0f));
        // TODO (cerinta 3): campul de asteroizi, desenat instantiat (glDrawElementsInstanced).

        camera.SetPosition({0.0f, 5.0f, 30.0f});
        camera.farPlane = 40000.0f;
        controller.moveSpeed = 40.0f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 2): controlul navei (cuaternioni) si camera care o urmareste.
        controller.Update(GetInput(), dt);
    }

    void OnRender() override
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        skyRenderer.Draw(sky, camera.ViewMatrix(), camera.ProjectionMatrix(AspectRatio()), static_cast<float>(Time()));
        scene->Begin(camera, AspectRatio(), sky);
        scene->Draw(*placeholder, glm::mat4(1.0f), {.color = {0.8f, 0.8f, 0.85f, 1.0f}, .specular = 0.5f});
        // TODO (cerinta 4): laserele, cu bloom (randare in framebuffer RGBA16F, extragere, blur, compunere).
    }

    std::optional<smmg::fx::SceneShader> scene;
    std::optional<smmg::Mesh> placeholder;
    smmg::fx::SkyState sky;
    smmg::fx::SkyRenderer skyRenderer;
    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    Space app;
    return app.Run();
}
