#include "smmg/fx/Clouds.h"

#include <glm/gtc/constants.hpp>

#include <cmath>
#include <random>

namespace smmg::fx {

CloudLayer::CloudLayer(int count, float area, float alt, unsigned int seed) : areaSize(area), altitude(alt)
{
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> u(0.0f, 1.0f);
    clouds.resize(static_cast<std::size_t>(count));
    for (Cloud& c : clouds) {
        c.center = {(u(rng) - 0.5f) * area, alt + (u(rng) - 0.5f) * 0.15f * alt, (u(rng) - 0.5f) * area};
        c.threshold = u(rng);
        const float scale = 250.0f + 450.0f * u(rng);
        const int puffs = 6 + static_cast<int>(u(rng) * 8.0f);
        for (int i = 0; i < puffs; ++i) {
            Puff p;
            const float a = u(rng) * glm::two_pi<float>();
            const float r = std::sqrt(u(rng)) * scale;
            p.offset = {std::cos(a) * r, (u(rng) - 0.3f) * 0.35f * scale, std::sin(a) * r * 0.6f};
            p.size = scale * (0.7f + 0.6f * u(rng));
            p.rotation = u(rng) * glm::two_pi<float>();
            c.puffs.push_back(p);
        }
    }
}

void CloudLayer::Update(float deltaTime)
{
    drift += wind * deltaTime;
}

glm::vec3 CloudLayer::CloudCenter(std::size_t i) const
{
    glm::vec3 c = clouds[i].center + glm::vec3(drift.x, 0.0f, drift.y);
    // Norii se reiau pe un tor de latura areaSize, ca vantul sa nu-i duca departe.
    const float half = 0.5f * areaSize;
    c.x = std::fmod(c.x + half, areaSize);
    c.z = std::fmod(c.z + half, areaSize);
    c.x = (c.x < 0.0f ? c.x + areaSize : c.x) - half;
    c.z = (c.z < 0.0f ? c.z + areaSize : c.z) - half;
    return c;
}

void CloudLayer::Draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition,
                      const SkyState& sky) const
{
    scratch.clear();
    // Culoarea: lumina directa a soarelui pe partea de sus + lumina cerului.
    const glm::vec3 lit = glm::min(sky.lightColor * 0.9f + sky.ambient * 1.2f + sky.horizonColor * 0.25f, glm::vec3(1.0f));
    const glm::vec3 shade = sky.ambient * 1.4f + sky.horizonColor * 0.3f;
    for (std::size_t i = 0; i < clouds.size(); ++i) {
        const Cloud& c = clouds[i];
        if (c.threshold > coverage) {
            continue;
        }
        const glm::vec3 center = CloudCenter(i);
        const float distance = glm::length(glm::vec2(center.x - cameraPosition.x, center.z - cameraPosition.z));
        const float fade = 1.0f - glm::smoothstep(0.35f * areaSize, 0.5f * areaSize, distance);
        for (const Puff& p : c.puffs) {
            Billboard b;
            b.position = center + p.offset;
            b.size = p.size;
            b.rotation = p.rotation;
            const float top = glm::clamp(0.5f + p.offset.y / (0.4f * p.size), 0.0f, 1.0f);
            b.color = glm::vec4(glm::mix(shade, lit, top), opacity * fade);
            scratch.push_back(b);
        }
    }
    BillboardBatch::SortBackToFront(scratch, cameraPosition);
    batch.Draw(scratch, view, projection, BillboardBatch::PuffTexture(), BlendMode::Alpha);
}

} // namespace smmg::fx
