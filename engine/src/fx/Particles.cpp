#include "smmg/fx/Particles.h"

#include <glm/gtc/constants.hpp>

#include <algorithm>

namespace smmg::fx {

ParticleSystem::ParticleSystem(int maxCount, unsigned int seed) : maxParticles(maxCount), rng(seed)
{
    particles.reserve(static_cast<std::size_t>(maxCount));
}

float ParticleSystem::Rand()
{
    return std::uniform_real_distribution<float>(-1.0f, 1.0f)(rng);
}

void ParticleSystem::Spawn()
{
    if (static_cast<int>(particles.size()) >= maxParticles) {
        return;
    }
    const ParticleSettings& s = settings;
    Particle p;
    glm::vec3 offset(Rand(), Rand(), Rand());
    if (glm::length(offset) > 1.0f) {
        offset = glm::normalize(offset);
    }
    p.position = position + offset * s.positionJitter;
    p.velocity = s.velocity + glm::vec3(Rand(), Rand(), Rand()) * s.velocityJitter;
    p.age = 0.0f;
    p.lifetime = std::max(0.05f, s.lifetime + Rand() * s.lifetimeJitter);
    p.rotation = Rand() * glm::pi<float>();
    p.spin = Rand() * s.spin;
    particles.push_back(p);
}

void ParticleSystem::Burst(int count)
{
    for (int i = 0; i < count; ++i) {
        Spawn();
    }
}

void ParticleSystem::Update(float dt)
{
    if (emitting) {
        accumulator += settings.rate * dt;
        while (accumulator >= 1.0f) {
            Spawn();
            accumulator -= 1.0f;
        }
    }
    const float dragFactor = std::max(0.0f, 1.0f - settings.drag * dt);
    for (Particle& p : particles) {
        p.velocity = (p.velocity + settings.acceleration * dt) * dragFactor;
        p.position += p.velocity * dt;
        p.rotation += p.spin * dt;
        p.age += dt;
    }
    particles.erase(std::remove_if(particles.begin(), particles.end(), [](const Particle& p) { return p.age >= p.lifetime; }),
                    particles.end());
}

void ParticleSystem::Draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition) const
{
    scratch.clear();
    scratch.reserve(particles.size());
    for (const Particle& p : particles) {
        const float t = p.age / p.lifetime;
        Billboard b;
        b.position = p.position;
        b.size = glm::mix(settings.sizeStart, settings.sizeEnd, t);
        b.color = glm::mix(settings.colorStart, settings.colorEnd, t);
        b.rotation = p.rotation;
        scratch.push_back(b);
    }
    if (settings.blend == BlendMode::Alpha) {
        BillboardBatch::SortBackToFront(scratch, cameraPosition);
    }
    batch.Draw(scratch, view, projection, texture ? *texture : BillboardBatch::SoftCircleTexture(), settings.blend);
}

} // namespace smmg::fx
