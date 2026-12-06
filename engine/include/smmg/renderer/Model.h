#pragma once

#include "smmg/gl/Shader.h"
#include "smmg/gl/Texture.h"
#include "smmg/renderer/Mesh.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace smmg {

// Materialul unei parti de model: texturile si culorile citite de Assimp.
struct Material {
    std::shared_ptr<gl::Texture2D> diffuse;
    std::shared_ptr<gl::Texture2D> specular;
    std::shared_ptr<gl::Texture2D> normal;
    glm::vec3 diffuseColor{0.8f};
    glm::vec3 specularColor{0.5f};
    float shininess = 32.0f;
};

// Model 3D incarcat cu Assimp (OBJ, FBX, glTF, 3DS). Poate fi doar mutat.
//
// La desenare, texturile se leaga la unitatile 0 (diffuse), 1 (specular), 2 (normal),
// iar in shader se seteaza:
//   uniform sampler2D material.diffuse;   uniform bool material.hasDiffuse;
//   uniform sampler2D material.specular;  uniform bool material.hasSpecular;
//   uniform sampler2D material.normal;    uniform bool material.hasNormal;
//   uniform vec3 material.diffuseColor;   uniform vec3 material.specularColor;
//   uniform float material.shininess;
class Model {
public:
    explicit Model(const std::string& path, bool flipUVs = true);

    Model(Model&&) noexcept = default;
    Model& operator=(Model&&) noexcept = default;

    void Draw(const gl::Shader& shader) const;

    // Parcurge partile modelului: f(const Mesh&, const Material&). Util cand desenati cu propriul shader
    // (de exemplu in harta de umbre sau cu fx::SceneShader, care are alte uniforme).
    template <class F>
    void ForEachPart(F&& f) const
    {
        for (const Part& part : parts) {
            f(part.mesh, materials[part.material]);
        }
    }

    std::size_t MeshCount() const { return parts.size(); }
    // Cutia de incadrare (axis-aligned bounding box) a modelului, in coordonate locale.
    glm::vec3 BoundsMin() const { return boundsMin; }
    glm::vec3 BoundsMax() const { return boundsMax; }

private:
    struct Part {
        Mesh mesh;
        std::size_t material;
    };

    std::vector<Part> parts;
    std::vector<Material> materials;
    std::string directory;
    glm::vec3 boundsMin{0.0f};
    glm::vec3 boundsMax{0.0f};
};

} // namespace smmg
