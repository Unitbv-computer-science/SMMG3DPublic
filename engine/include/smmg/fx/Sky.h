#pragma once

#include "smmg/gl/Buffer.h"
#include "smmg/gl/Shader.h"

#include <glm/glm.hpp>

#include <memory>

namespace smmg::fx {

// Starea cerului la un moment al zilei: de unde vine lumina si ce culori are.
struct SkyState {
    float hours = 12.0f;             // ora locala, 0..24
    glm::vec3 sunDirection{0, 1, 0}; // directia SPRE soare (unitar); y < 0 noaptea
    glm::vec3 moonDirection{0, -1, 0};
    float sunElevation = 90.0f;      // grade deasupra orizontului
    // Lumina principala pentru scena (soarele ziua, luna noaptea): directia spre sursa si culoarea ei.
    glm::vec3 lightDirection{0, 1, 0};
    glm::vec3 lightColor{1.0f};
    glm::vec3 ambient{0.3f};         // lumina ambientala (cerul)
    glm::vec3 zenithColor{0.25f, 0.45f, 0.85f};
    glm::vec3 horizonColor{0.65f, 0.8f, 0.95f};
    glm::vec3 fogColor{0.65f, 0.8f, 0.95f}; // culoarea potrivita pentru ceata spre orizont
    float starVisibility = 0.0f;     // 0 ziua, 1 noaptea adanca
    float night = 0.0f;              // 0 ziua, 1 noaptea (pentru a aprinde felinare, faruri, lumini de pista)
};

// Ciclul zi-noapte: pozitia soarelui dupa ora, latitudine si ziua din an (model astronomic simplificat).
//
//   smmg::fx::DayNightCycle cycle;      // implicit Brasov (45.6 N), 21 iunie, ora 12
//   cycle.speed = 0.5f;                 // ore pe secunda (0 = timpul sta pe loc)
//   const smmg::fx::SkyState& sky = cycle.Update(dt);
//
// Axele lumii: x spre est, y in sus, z spre sud (nordul este -Z), la fel ca terenurile din SRTM.
class DayNightCycle {
public:
    float hours = 12.0f;
    float speed = 0.0f;       // ore de joc pe secunda reala
    float latitude = 45.6f;   // grade
    int dayOfYear = 172;      // 1..365 (172 = 21 iunie)

    const SkyState& Update(float deltaTime);
    const SkyState& State() const { return state; }
    // Recalculeaza starea fara sa avanseze timpul (de exemplu dupa ce ora a fost schimbata din ImGui).
    const SkyState& Recompute();

private:
    SkyState state;
};

// Deseneaza cerul procedural (gradient, soare, luna, stele) pe tot ecranul, in spatele scenei.
// Se apeleaza dupa ce scena opaca a fost desenata (testul de adancime pastreaza doar fundalul) sau
// la inceputul cadrului; nu scrie in bufferul de adancime.
class SkyRenderer {
public:
    SkyRenderer();
    void Draw(const SkyState& sky, const glm::mat4& view, const glm::mat4& projection, float timeSeconds = 0.0f) const;

private:
    gl::VertexArray vao;
    std::unique_ptr<gl::Shader> shader;
};

} // namespace smmg::fx
