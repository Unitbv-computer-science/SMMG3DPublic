// Proiect 18 - Globul Pamantului. Punct de plecare.
// Cerintele sunt in ../README.md; locurile de completat sunt marcate cu TODO (cerinta N).

#include <smmg/smmg.h>

#include <optional>

class Globe : public smmg::Application {
public:
    Globe() : Application({.title = "Proiect 18 - Globul Pamantului", .clearColor = {0, 0, 0}}) {}

private:
    void OnInit() override
    {
        shader.emplace(smmg::paths::Lab("shaders/globe.vert"), smmg::paths::Lab("shaders/globe.frag"));
        colorMap.emplace(smmg::paths::Resource("geo/earth_color.jpg"));
        sphere.emplace(smmg::geometry::Sphere(1.0f, 128, 64));

        // TODO (cerinta 2): granitele din geo/borders.geojson (smmg::geo::LoadGeoJson, geo::LatLonToSphere).
        // TODO (cerinta 3): capitalele din geo/capitals.geojson.

        camera.SetPosition({0.0f, 0.8f, 3.0f});
        camera.LookAt(glm::vec3(0.0f));
        camera.nearPlane = 0.01f;
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float dt) override
    {
        // TODO (cerinta 5): Pamantul se roteste in jurul axei inclinate, Luna orbiteaza.
        (void)dt;
        // TODO: camera care se roteste in jurul globului cu mouse-ul, zoom cu rotita.
    }

    void OnRender() override
    {
        // TODO (cerinta 6): cer cu stele (smmg::fx::SkyRenderer cu un SkyState de noapte).
        shader->Use();
        shader->Set("uModel", glm::mat4(1.0f));
        shader->Set("uView", camera.ViewMatrix());
        shader->Set("uProjection", camera.ProjectionMatrix(AspectRatio()));
        shader->Set("uSunDir", glm::normalize(glm::vec3(1.0f, 0.2f, 0.5f)));
        shader->Set("uColorMap", 0);
        colorMap->Bind(0);
        sphere->Draw();
    }

    void OnGui() override
    {
        // TODO (cerinta 3): numele capitalelor ca etichete (smmg::hud::Label), doar pe fata vizibila.
    }

    std::optional<smmg::gl::Shader> shader;
    std::optional<smmg::gl::Texture2D> colorMap;
    std::optional<smmg::Mesh> sphere;
    smmg::Camera camera;
};

int main()
{
    Globe app;
    return app.Run();
}
