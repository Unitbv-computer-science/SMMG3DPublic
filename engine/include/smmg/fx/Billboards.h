#pragma once

#include "smmg/gl/Buffer.h"
#include "smmg/gl/Shader.h"
#include "smmg/gl/Texture.h"

#include <glm/glm.hpp>

#include <memory>
#include <vector>

namespace smmg::fx {

// Un dreptunghi intors mereu spre camera: centrul, latura (metri), culoarea (inmultita cu textura) si rotatia
// in planul ecranului (radiani).
struct Billboard {
    glm::vec3 position{0.0f};
    float size = 1.0f;
    glm::vec4 color{1.0f};
    float rotation = 0.0f;
};

enum class BlendMode { Alpha, Additive };

// Deseneaza multe billboard-uri dintr-un singur apel (instantiere). Folosit de particule si de nori,
// dar si direct: copaci departati, lumini de pista vazute de departe, flacari, etichete grafice.
class BillboardBatch {
public:
    BillboardBatch();

    // Pentru BlendMode::Alpha billboard-urile trebuie trimise de la cel mai departat la cel mai apropiat
    // (SortBackToFront), altfel transparenta arata gresit.
    void Draw(const std::vector<Billboard>& items, const glm::mat4& view, const glm::mat4& projection,
              const gl::Texture2D& texture, BlendMode mode = BlendMode::Alpha) const;

    static void SortBackToFront(std::vector<Billboard>& items, const glm::vec3& cameraPosition);

    // Texturi generate, utile pentru particule si nori (RGBA, alb, cu alfa in canalul 4).
    static const gl::Texture2D& SoftCircleTexture(); // disc cu margini estompate
    static const gl::Texture2D& PuffTexture();       // ghemotoc de nor, cu zgomot

private:
    gl::VertexArray vao;
    gl::Buffer quad;
    mutable gl::Buffer instances;
    std::unique_ptr<gl::Shader> shader;
};

} // namespace smmg::fx
