#pragma once

#include "smmg/fx/Billboards.h"

#include <glm/glm.hpp>

#include <random>
#include <vector>

namespace smmg::fx {

// Parametrii unui emitator de particule. Valorile "Jitter" sunt abaterea maxima aleatoare (+/-).
struct ParticleSettings {
    float rate = 50.0f;                     // particule pe secunda cand emitting = true
    float lifetime = 2.0f;                  // secunde
    float lifetimeJitter = 0.5f;
    glm::vec3 velocity{0.0f, 1.0f, 0.0f};   // viteza initiala (m/s)
    glm::vec3 velocityJitter{0.3f};
    glm::vec3 acceleration{0.0f};           // de exemplu gravitatia (0, -9.81, 0) sau flotabilitatea bulelor
    float drag = 0.0f;                      // franare proportionala cu viteza (1/s)
    float positionJitter = 0.1f;            // raza zonei din jurul emitatorului
    float sizeStart = 0.2f;
    float sizeEnd = 0.6f;
    glm::vec4 colorStart{1.0f};
    glm::vec4 colorEnd{1.0f, 1.0f, 1.0f, 0.0f};
    float spin = 0.0f;                      // rotatie (rad/s), aleator in [-spin, spin]
    BlendMode blend = BlendMode::Alpha;     // Additive pentru foc, scantei, lasere
};

// Un sistem de particule simplu, simulat pe CPU si desenat cu billboard-uri instantiate.
//
//   smmg::fx::ParticleSystem smoke;
//   smoke.settings.velocity = {0, 2, 0};
//   smoke.settings.colorStart = {0.3f, 0.3f, 0.3f, 0.6f};
//   smoke.position = chimneyTop;          // se poate muta la fiecare cadru
//   smoke.Update(dt);
//   smoke.Draw(view, projection, camera.Position());   // dupa scena opaca
//
// Exemple de folosire: bule in acvariu, fum de locomotiva, praf la tancuri, explozii (Burst), ploaie, zapada.
class ParticleSystem {
public:
    explicit ParticleSystem(int maxParticles = 4000, unsigned int seed = 1);

    ParticleSettings settings;
    glm::vec3 position{0.0f}; // pozitia emitatorului
    bool emitting = true;
    const gl::Texture2D* texture = nullptr; // implicit BillboardBatch::SoftCircleTexture()

    void Burst(int count);   // emite imediat 'count' particule (explozii, impacturi)
    void Update(float deltaTime);
    void Draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition) const;
    void Clear() { particles.clear(); }
    int Count() const { return static_cast<int>(particles.size()); }

private:
    struct Particle {
        glm::vec3 position;
        glm::vec3 velocity;
        float age;
        float lifetime;
        float rotation;
        float spin;
    };
    void Spawn();
    float Rand(); // [-1, 1]

    std::vector<Particle> particles;
    int maxParticles;
    float accumulator = 0.0f;
    std::mt19937 rng;
    BillboardBatch batch;
    mutable std::vector<Billboard> scratch;
};

} // namespace smmg::fx
