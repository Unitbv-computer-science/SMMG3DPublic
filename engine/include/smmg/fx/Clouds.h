#pragma once

#include "smmg/fx/Billboards.h"
#include "smmg/fx/Sky.h"

#include <glm/glm.hpp>

#include <vector>

namespace smmg::fx {

// Un strat de nori din "ghemotoace" (billboard-uri cu textura de zgomot), luminati dupa culoarea cerului.
//
//   smmg::fx::CloudLayer clouds(/*count=*/120, /*areaSize=*/20000.0f, /*altitude=*/1800.0f);
//   clouds.Update(dt);
//   clouds.Draw(view, projection, camera.Position(), sky);   // dupa scena opaca
class CloudLayer {
public:
    CloudLayer(int count = 120, float areaSize = 20000.0f, float altitude = 1500.0f, unsigned int seed = 1);

    glm::vec2 wind{6.0f, 2.0f}; // m/s pe X si Z
    float coverage = 0.6f;      // 0..1: cati nori se vad
    float opacity = 0.85f;

    void Update(float deltaTime);
    void Draw(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition,
              const SkyState& sky) const;

    // Pozitia centrului norului i (de exemplu pentru umbre false sau pentru a zbura prin nori).
    std::size_t Count() const { return clouds.size(); }
    glm::vec3 CloudCenter(std::size_t i) const;

private:
    struct Puff {
        glm::vec3 offset;
        float size;
        float rotation;
    };
    struct Cloud {
        glm::vec3 center;
        float threshold; // norul apare cand coverage > threshold
        std::vector<Puff> puffs;
    };

    std::vector<Cloud> clouds;
    float areaSize;
    float altitude;
    glm::vec2 drift{0.0f};
    BillboardBatch batch;
    mutable std::vector<Billboard> scratch;
};

} // namespace smmg::fx
