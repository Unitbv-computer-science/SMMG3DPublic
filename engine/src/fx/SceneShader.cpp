#include "smmg/fx/SceneShader.h"

#include "smmg/core/Paths.h"
#include "smmg/renderer/Mesh.h"
#if SMMG_WITH_ASSIMP
#include "smmg/renderer/Model.h"
#endif
#include "smmg/scene/Camera.h"
#include "smmg/scene/Transform.h"

namespace smmg::fx {

SceneShader::SceneShader()
    : SceneShader(paths::Resource("shaders/kit/scene.vert"), paths::Resource("shaders/kit/scene.frag"))
{
}

SceneShader::SceneShader(const std::string& vertexPath, const std::string& fragmentPath)
    : shader(vertexPath, fragmentPath)
{
}

void SceneShader::Begin(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye,
                        const SkyState& sky, float fogDensity)
{
    shader.Use();
    shader.Set("uView", view);
    shader.Set("uProjection", projection);
    shader.Set("uViewPos", eye);
    shader.Set("uLightDir", sky.lightDirection);
    shader.Set("uLightColor", sky.lightColor);
    shader.Set("uAmbient", sky.ambient);
    shader.Set("uFogColor", sky.fogColor);
    shader.Set("uFogDensity", fogDensity);
    shader.Set("uTexture", 0);
}

void SceneShader::Begin(const Camera& camera, float aspectRatio, const SkyState& sky, float fogDensity)
{
    Begin(camera.ViewMatrix(), camera.ProjectionMatrix(aspectRatio), camera.Position(), sky, fogDensity);
}

void SceneShader::Draw(const Mesh& mesh, const glm::mat4& model, const Material& material)
{
    shader.Use();
    shader.Set("uModel", model);
    shader.Set("uNormalMatrix", Transform::NormalMatrix(model));
    shader.Set("uColor", material.color);
    shader.Set("uUseTexture", material.texture != nullptr);
    shader.Set("uTiling", material.tiling);
    shader.Set("uSpecular", material.specular);
    shader.Set("uShininess", material.shininess);
    shader.Set("uEmissive", material.emissive);
    if (material.texture) {
        material.texture->Bind(0);
    }
    mesh.Draw();
}

#if SMMG_WITH_ASSIMP
void SceneShader::Draw(const Model& object, const glm::mat4& model, const glm::vec4& tint)
{
    object.ForEachPart([&](const Mesh& mesh, const smmg::Material& part) {
        Material m;
        m.color = tint * glm::vec4(part.diffuseColor, 1.0f);
        m.texture = part.diffuse.get();
        m.specular = glm::clamp((part.specularColor.r + part.specularColor.g + part.specularColor.b) / 3.0f, 0.0f, 1.0f);
        m.shininess = part.shininess;
        Draw(mesh, model, m);
    });
}
#endif

} // namespace smmg::fx
