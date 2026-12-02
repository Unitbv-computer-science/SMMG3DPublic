// Laborator 7 - Modele 3D, graf de scena, normal mapping
//
// Codul de baza incarca modelele (elicopter si tanc, din piese separate), podeaua si zidul.
// Rezolvati cerintele marcate cu TODO (aici, in SceneNode.h si in shaders/model.*).
// Cerintele complete sunt in README.md.
//
// Taste: Esc iese, F5 reincarca shaderele, click dreapta + mouse roteste camera, WASD/QE misca camera.

#include "SceneNode.h"

#include <glm/gtc/quaternion.hpp>

#include <array>
#include <cmath>
#include <optional>

namespace {

constexpr float kTankRadius = 1.7f; // cercul care aproximeaza tancul pentru coliziuni

struct Box2D {
    glm::vec2 min, max; // in planul XZ
};

bool CircleIntersectsBox(const glm::vec2& c, float r, const Box2D& b)
{
    const glm::vec2 closest = glm::clamp(c, b.min, b.max);
    return glm::length(c - closest) < r;
}

} // namespace

class Lab07 : public smmg::Application {
public:
    Lab07() : Application({.title = "Lab 7 - Modele si graf de scena"}) {}

private:
    void OnInit() override
    {
        using smmg::paths::Resource;
        shader = smmg::gl::Shader(smmg::paths::Lab("shaders/model.vert"), smmg::paths::Lab("shaders/model.frag"));

        // Fiecare piesa mobila este un model separat, cu originea in punctul ei de rotatie.
        heliBody.emplace(Resource("models/helicopter/body.obj"));
        heliRotor.emplace(Resource("models/helicopter/rotor.obj"));
        heliTail.emplace(Resource("models/helicopter/tail_rotor.obj"));
        tankHull.emplace(Resource("models/tank/hull.obj"));
        tankTurret.emplace(Resource("models/tank/turret.obj"));

        helicopter = std::make_unique<SceneNode>("elicopter", &*heliBody);
        // TODO (cerinta 2): adaugati elicopterului copiii 'rotor' (heliRotor, la (0, 1.9, 0) fata de corp)
        // si 'tailRotor' (heliTail, la (0.15, 1.45, 2.95)). Pozitiile sunt in coordonatele corpului.

        for (int i = 0; i < 2; ++i) {
            tanks[i] = std::make_unique<SceneNode>(i == 0 ? "tancul tau" : "tanc", &*tankHull);
            // TODO (cerinta 2): turela (tankTurret) este copilul tancului, la (0, 0.78, 0.1).
        }
        tankPosition[0] = {-4.0f, 4.0f};
        tankPosition[1] = {4.0f, 2.0f};
        tankYaw[1] = 120.0f;

        // Podeaua si zidul nu sunt modele: mesh-uri generate, cu texturi puse de noi.
        ground.emplace(smmg::geometry::Grid(60.0f, 60.0f, 1, 1));
        smmg::MeshData wallData = smmg::geometry::Box(kWallSize.x, kWallSize.y, kWallSize.z);
        wallData.ComputeTangents();
        wall.emplace(wallData);
        stones.emplace(Resource("textures/stones.png"), smmg::gl::TextureOptions{.srgb = false});
        bricks.emplace(Resource("textures/bricks.png"));
        bricksNormal.emplace(Resource("textures/bricks_normal.png"));

        clearColor = {0.55f, 0.7f, 0.85f};
        glEnable(GL_DEPTH_TEST);
    }

    void OnUpdate(float deltaTime) override
    {
        controller.Update(GetInput(), deltaTime);
        time += deltaTime;
        AnimateHelicopter(deltaTime);
        DriveTank(deltaTime);
    }

    // Elicopterul zboara in cerc; rotoarele se rotesc fata de corp.
    void AnimateHelicopter(float deltaTime)
    {
        // TODO (cerinta 3):
        //  - rotorul se roteste in jurul axei OY a corpului, rotorul de coada in jurul axei OX
        //    (transform.rotation = glm::angleAxis(unghi, axa)), cu turatia rotorSpeed (radiani pe secunda);
        //  - elicopterul zboara pe un cerc de raza flightRadius la inaltimea flightHeight, cu viteza
        //    flightSpeed (unghiul de pe cerc este time * flightSpeed / flightRadius);
        //  - botul elicopterului (spre -Z in model) este orientat pe directia de mers, iar elicopterul
        //    este putin inclinat spre interiorul cercului.
        (void)deltaTime;
    }

    // Tancul se conduce cu sagetile, turela se roteste cu Z / X.
    void DriveTank(float deltaTime)
    {
        const smmg::Input& input = GetInput();
        if (input.IsKeyDown(GLFW_KEY_LEFT)) tankYaw[0] += 70.0f * deltaTime;
        if (input.IsKeyDown(GLFW_KEY_RIGHT)) tankYaw[0] -= 70.0f * deltaTime;
        if (input.IsKeyDown(GLFW_KEY_Z)) turretYaw += 60.0f * deltaTime;
        if (input.IsKeyDown(GLFW_KEY_X)) turretYaw -= 60.0f * deltaTime;

        // TODO (cerinta 4): sagetile sus / jos muta tancul inainte / inapoi pe directia lui
        // (fata tancului este spre -Z, deci directia este (-sin(yaw), -cos(yaw)) in planul XZ).
        // Pozitia noua se accepta doar daca cercul de raza kTankRadius nu intersecteaza celalalt tanc
        // si nici zidul (WallBox(), CircleIntersectsBox). Setati 'collision' cand miscarea este blocata.

        for (int i = 0; i < 2; ++i) {
            tanks[i]->transform.position = {tankPosition[i].x, 0.0f, tankPosition[i].y};
            tanks[i]->transform.SetEulerDegrees({0.0f, tankYaw[i], 0.0f});
        }
        if (turrets[0] && turrets[1]) {
            turrets[0]->transform.SetEulerDegrees({0.0f, turretYaw, 0.0f});
            turrets[1]->transform.SetEulerDegrees({0.0f, 40.0f * std::sin(time * 0.7f), 0.0f});
        }
    }

    Box2D WallBox() const
    {
        const glm::vec2 c(kWallPosition.x, kWallPosition.z);
        const glm::vec2 h(kWallSize.x * 0.5f, kWallSize.z * 0.5f);
        return {c - h, c + h};
    }

    void OnRender() override
    {
        shader.Use();
        shader.Set("uView", camera.ViewMatrix());
        shader.Set("uProjection", camera.ProjectionMatrix(AspectRatio()));
        shader.Set("uViewPos", camera.Position());
        shader.Set("uUseNormalMap", normalMapping);

        DrawTextured(*ground, glm::mat4(1.0f), *stones, nullptr, glm::vec2(12.0f));
        smmg::Transform wallTransform;
        wallTransform.position = kWallPosition;
        DrawTextured(*wall, wallTransform.Matrix(), *bricks, &*bricksNormal, glm::vec2(2.0f, 1.0f));

        shader.Set("uTiling", glm::vec2(1.0f));
        helicopter->Draw(shader);
        for (const auto& tank : tanks) {
            tank->Draw(shader);
        }
    }

    // Un mesh cu texturi date de noi: completam aceleasi variabile pe care le seteaza Model::Draw.
    void DrawTextured(const smmg::Mesh& mesh, const glm::mat4& model, const smmg::gl::Texture2D& diffuse,
                      const smmg::gl::Texture2D* normal, const glm::vec2& tiling)
    {
        diffuse.Bind(0);
        if (normal) {
            normal->Bind(2);
        }
        shader.Set("material.diffuse", 0);
        shader.Set("material.normal", 2);
        shader.Set("material.hasDiffuse", true);
        shader.Set("material.hasSpecular", false);
        shader.Set("material.hasNormal", normal != nullptr);
        shader.Set("material.specularColor", glm::vec3(0.2f));
        shader.Set("material.shininess", 16.0f);
        shader.Set("uTiling", tiling);
        shader.Set("uModel", model);
        shader.Set("uNormalMatrix", smmg::Transform::NormalMatrix(model));
        mesh.Draw();
    }

    void OnGui() override
    {
        ImGui::Begin("Laborator 7", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Camera: click dreapta + mouse, WASD/QE");
        ImGui::Text("Tanc: sageti, turela: Z / X");
        ImGui::SeparatorText("3. Elicopter");
        ImGui::SliderFloat("Turatie rotor", &rotorSpeed, 0.0f, 40.0f);
        ImGui::SliderFloat("Raza zborului", &flightRadius, 5.0f, 25.0f);
        ImGui::SliderFloat("Altitudine", &flightHeight, 2.0f, 15.0f);
        ImGui::SliderFloat("Viteza", &flightSpeed, 0.0f, 15.0f);
        ImGui::SeparatorText("4. Tanc");
        ImGui::Text("Pozitie (%.1f, %.1f), coliziune: %s", tankPosition[0].x, tankPosition[0].y,
                    collision ? "DA" : "nu");
        ImGui::SeparatorText("5. Normal mapping");
        ImGui::Checkbox("Harta de normale pe zid", &normalMapping);
        ImGui::End();
    }

    static constexpr glm::vec3 kWallSize{8.0f, 3.0f, 0.5f};
    static constexpr glm::vec3 kWallPosition{0.0f, 1.5f, -3.0f};

    smmg::gl::Shader shader;
    std::optional<smmg::Model> heliBody, heliRotor, heliTail, tankHull, tankTurret;
    std::optional<smmg::Mesh> ground, wall;
    std::optional<smmg::gl::Texture2D> stones, bricks, bricksNormal;

    std::unique_ptr<SceneNode> helicopter;
    SceneNode* rotor = nullptr;
    SceneNode* tailRotor = nullptr;
    std::array<std::unique_ptr<SceneNode>, 2> tanks;
    std::array<SceneNode*, 2> turrets{};
    std::array<glm::vec2, 2> tankPosition{};
    std::array<float, 2> tankYaw{};
    float turretYaw = 0.0f;
    bool collision = false;

    smmg::Camera camera{{0.0f, 7.0f, 16.0f}, -90.0f, -22.0f};
    smmg::CameraController controller{camera};
    float time = 0.0f;
    float rotorAngle = 0.0f;
    float rotorSpeed = 25.0f;
    float flightRadius = 12.0f;
    float flightHeight = 7.0f;
    float flightSpeed = 6.0f;
    bool normalMapping = true;
};

int main()
{
    Lab07 app;
    return app.Run();
}
