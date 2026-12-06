#pragma once

#include "smmg/fx/Sky.h"
#include "smmg/gl/Shader.h"
#include "smmg/gl/Texture.h"

#include <glm/glm.hpp>
#include <string>

namespace smmg {
class Camera;
class Mesh;
class Model;
} // namespace smmg

namespace smmg::fx {

// Aspectul unui obiect desenat cu SceneShader.
struct Material {
    glm::vec4 color{1.0f};                   // inmultita cu textura si cu culoarea varfurilor
    const gl::Texture2D* texture = nullptr;  // optionala
    glm::vec2 tiling{1.0f};
    float specular = 0.2f;
    float shininess = 32.0f;
    glm::vec3 emissive{0.0f};                // lumina proprie: geamuri aprinse, lava, becuri
};

// Shader-ul de scena al kit-ului (resources/shaders/kit/scene.*): o lumina directionala venita din SkyState
// (soarele ziua, luna noaptea), lumina ambientala, textura sau culoare, culoarea varfurilor si ceata.
// Este un punct de plecare: pentru lumini punctiforme, spoturi sau umbre scrieti propriul shader (laboratoarele
// 6 si 8) si il dati constructorului; uniformele de mai jos trebuie sa existe si in el.
class SceneShader {
public:
    SceneShader();
    SceneShader(const std::string& vertexPath, const std::string& fragmentPath);

    // Seteaza camera, lumina si ceata pentru toate obiectele desenate pana la urmatorul Begin.
    void Begin(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye, const SkyState& sky,
               float fogDensity = 0.0f);
    void Begin(const Camera& camera, float aspectRatio, const SkyState& sky, float fogDensity = 0.0f);

    void Draw(const Mesh& mesh, const glm::mat4& model, const Material& material = {});
#if SMMG_WITH_ASSIMP
    // Un model incarcat din fisier, cu textura si culoarea fiecarei parti. 'tint' inmulteste culoarea.
    void Draw(const Model& object, const glm::mat4& model, const glm::vec4& tint = glm::vec4(1.0f));
#endif

    gl::Shader& Program() { return shader; }

private:
    gl::Shader shader;
};

} // namespace smmg::fx
