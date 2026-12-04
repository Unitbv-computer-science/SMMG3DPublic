// Demonstratie a kit-ului de proiect: relief real din SRTM cu imagine satelitara, cer zi-noapte, nori,
// particule, deplasare pe un traseu (spline), instrumente de bord si etichete.
//
// Taste: click dreapta + mouse = privire, W A S D / Q E = deplasare, F = mers pe teren / zbor liber.

#include <smmg/smmg.h>

#include <cstdlib>
#include <memory>
#include <optional>

namespace geo = smmg::geo;
namespace fx = smmg::fx;

class KitDemo : public smmg::Application {
public:
    KitDemo() : Application({.title = "SMMG3D - kit de proiect"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Resource;
        shader.emplace();

        // Relieful Tampa - Postavaru, 30 m intre esantioane, si imaginea Sentinel-2 a aceleiasi zone.
        tile = geo::LoadSrtm(Resource("geo/tampa_postavaru.r16"));
        field = geo::ToHeightField(tile);
        terrain.emplace(smmg::geometry::Terrain(field));
        satellite.emplace(Resource("geo/tampa_postavaru_sat.jpg"), smmg::gl::TextureOptions{.flipVertically = false});

        // Un traseu pe teren intre Piata Sfatului si Tampa, urmat de un "vehicul".
        const glm::vec2 a = geo::GeoToLocal(45.6427, 25.5887, tile.bounds); // Piata Sfatului
        const glm::vec2 b = geo::GeoToLocal(45.6365, 25.5956, tile.bounds); // Tampa
        const glm::vec2 c = geo::GeoToLocal(45.6290, 25.5850, tile.bounds);
        std::vector<glm::vec3> pts;
        for (glm::vec2 p : {a, b, c}) {
            pts.push_back({p.x, field.HeightAt(p.x, p.y) + 30.0f, p.y});
        }
        route = smmg::Spline(pts, true);
        routeMesh.emplace(smmg::geometry::Tube(route.Sample(20.0f), 4.0f, 8));
        vehicle.emplace(smmg::geometry::Box(30.0f, 12.0f, 60.0f));

        smoke.settings.velocity = {0.0f, 6.0f, 0.0f};
        smoke.settings.velocityJitter = {2.0f, 1.0f, 2.0f};
        smoke.settings.sizeStart = 10.0f;
        smoke.settings.sizeEnd = 45.0f;
        smoke.settings.lifetime = 6.0f;
        smoke.settings.rate = 12.0f;
        smoke.settings.colorStart = {0.35f, 0.35f, 0.38f, 0.55f};
        smoke.settings.colorEnd = {0.6f, 0.6f, 0.65f, 0.0f};

        if (const char* h = std::getenv("KIT_HOURS")) {
            cycle.hours = static_cast<float>(std::atof(h));
        }
        cycle.Recompute();

        const glm::vec2 start = geo::GeoToLocal(45.655, 25.575, tile.bounds);
        camera.SetPosition({start.x, field.HeightAt(start.x, start.y) + 450.0f, start.y});
        camera.LookAt({b.x, field.HeightAt(b.x, b.y), b.y});
        camera.farPlane = 40000.0f;
        camera.nearPlane = 1.0f;
        controller.moveSpeed = 250.0f;
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
    }

    void OnUpdate(float dt) override
    {
        controller.Update(GetInput(), dt);
        // Camera nu coboara niciodata sub teren.
        glm::vec3 p = camera.Position();
        const float ground = field.HeightAt(p.x, p.z) + 2.0f;
        if (walk || p.y < ground) {
            p.y = walk ? ground + 1.8f : ground;
            camera.SetPosition(p);
        }
        cycle.Update(dt);
        clouds.Update(dt);
        distance += 40.0f * dt;
        smoke.position = route.PositionAt(distance) + glm::vec3(0.0f, 10.0f, 0.0f);
        smoke.Update(dt);
    }

    void OnRender() override
    {
        const fx::SkyState& sky = cycle.State();
        const glm::mat4 view = camera.ViewMatrix();
        const glm::mat4 projection = camera.ProjectionMatrix(AspectRatio());

        shader->Begin(view, projection, camera.Position(), sky, 0.00004f);
        shader->Draw(*terrain, glm::mat4(1.0f), {.texture = &*satellite, .specular = 0.05f});
        shader->Draw(*routeMesh, glm::mat4(1.0f),
                     {.color = {1.0f, 0.6f, 0.1f, 1.0f}, .specular = 0.3f, .emissive = glm::vec3(0.4f, 0.2f, 0.0f) * sky.night});
        shader->Draw(*vehicle, route.FrameAt(distance), {.color = {0.2f, 0.4f, 0.9f, 1.0f}, .specular = 0.4f});

        sky_.Draw(sky, view, projection, static_cast<float>(Time()));
        clouds.Draw(view, projection, camera.Position(), sky);
        smoke.Draw(view, projection, camera.Position());
    }

    void OnGui() override
    {
        const glm::mat4 vp = camera.ProjectionMatrix(AspectRatio()) * camera.ViewMatrix();
        auto label = [&](double lat, double lon, const char* name) {
            const glm::vec2 p = geo::GeoToLocal(lat, lon, tile.bounds);
            const glm::vec3 w(p.x, field.HeightAt(p.x, p.y) + 20.0f, p.y);
            smmg::hud::Label(w, name, vp, IM_COL32(255, 255, 255, 230), glm::length(w - camera.Position()), 20000.0f);
        };
        label(45.6365, 25.5956, "Tampa (967 m)");
        label(45.5694, 25.5539, "Postavaru (1799 m)");
        label(45.5956, 25.5531, "Poiana Brasov");
        label(45.6427, 25.5887, "Piata Sfatului");

        const ImVec2 size = ImGui::GetIO().DisplaySize;
        const glm::vec3 p = camera.Position();
        const glm::dvec2 ll = geo::LocalToGeo(p.x, p.z, tile.bounds);
        smmg::hud::Gauge("altitudine", ImVec2(size.x - 110.0f, size.y - 110.0f), 90.0f, p.y, 0.0f, 3000.0f, "m", 10);
        smmg::hud::HeadingTape(ImVec2(0.5f * size.x - 150.0f, 12.0f), 300.0f, std::fmod(camera.Yaw() + 90.0f + 360.0f, 360.0f));
        smmg::hud::AttitudeIndicator(ImVec2(110.0f, size.y - 110.0f), 80.0f, camera.Pitch(), 0.0f);

        ImGui::SetNextWindowPos(ImVec2(10, 50), ImGuiCond_FirstUseEver);
        ImGui::Begin("Kit de proiect");
        ImGui::Text("Pozitie: %.5f N, %.5f E, %.0f m", ll.x, ll.y, p.y);
        ImGui::Text("Teren sub camera: %.0f m", field.HeightAt(p.x, p.z));
        ImGui::SliderFloat("Ora", &cycle.hours, 0.0f, 24.0f, "%.1f");
        ImGui::SliderFloat("Viteza timpului (h/s)", &cycle.speed, 0.0f, 2.0f);
        ImGui::SliderFloat("Nori", &clouds.coverage, 0.0f, 1.0f);
        ImGui::Checkbox("Mers pe teren (F)", &walk);
        ImGui::Text("Particule: %d", smoke.Count());
        ImGui::End();
        cycle.Recompute();
    }

    std::optional<fx::SceneShader> shader;
    geo::SrtmTile tile;
    geo::HeightField field;
    std::optional<smmg::Mesh> terrain;
    std::optional<smmg::gl::Texture2D> satellite;
    smmg::Spline route;
    std::optional<smmg::Mesh> routeMesh;
    std::optional<smmg::Mesh> vehicle;
    float distance = 0.0f;

    fx::DayNightCycle cycle;
    fx::SkyRenderer sky_;
    fx::CloudLayer clouds{90, 30000.0f, 2600.0f};
    fx::ParticleSystem smoke{800};
    bool walk = false;

    smmg::Camera camera;
    smmg::CameraController controller{camera};
};

int main()
{
    KitDemo app;
    return app.Run();
}
