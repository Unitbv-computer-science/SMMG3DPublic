#include "smmg/renderer/Model.h"

#include "smmg/core/Log.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <filesystem>
#include <limits>
#include <stdexcept>

namespace smmg {

namespace {

using TextureCache = std::unordered_map<std::string, std::shared_ptr<gl::Texture2D>>;

std::shared_ptr<gl::Texture2D> LoadMaterialTexture(const aiMaterial* material, aiTextureType type,
                                                   const std::string& directory, bool srgb, TextureCache& cache)
{
    if (material->GetTextureCount(type) == 0) {
        return nullptr;
    }
    aiString file;
    material->GetTexture(type, 0, &file);
    const std::string fullPath = (std::filesystem::path(directory) / file.C_Str()).lexically_normal().string();

    if (auto it = cache.find(fullPath); it != cache.end()) {
        return it->second;
    }
    try {
        gl::TextureOptions options;
        options.srgb = srgb;
        options.flipVertically = false; // aiProcess_FlipUVs a intors deja coordonatele
        auto texture = std::make_shared<gl::Texture2D>(fullPath, options);
        cache.emplace(fullPath, texture);
        return texture;
    } catch (const std::exception& e) {
        log::Warn("{}", e.what());
        cache.emplace(fullPath, nullptr);
        return nullptr;
    }
}

} // namespace

Model::Model(const std::string& path, bool flipUVs)
    : directory(std::filesystem::path(path).parent_path().string())
{
    Assimp::Importer importer;
    unsigned int flags = aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace |
                         aiProcess_JoinIdenticalVertices | aiProcess_PreTransformVertices;
    if (flipUVs) {
        flags |= aiProcess_FlipUVs;
    }
    const aiScene* scene = importer.ReadFile(path, flags);
    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
        throw std::runtime_error("Assimp nu poate incarca " + path + ": " + importer.GetErrorString());
    }

    TextureCache cache;
    materials.reserve(scene->mNumMaterials);
    for (unsigned int i = 0; i < scene->mNumMaterials; ++i) {
        const aiMaterial* src = scene->mMaterials[i];
        Material m;
        m.diffuse = LoadMaterialTexture(src, aiTextureType_DIFFUSE, directory, true, cache);
        m.specular = LoadMaterialTexture(src, aiTextureType_SPECULAR, directory, false, cache);
        m.normal = LoadMaterialTexture(src, aiTextureType_NORMALS, directory, false, cache);
        if (!m.normal) {
            m.normal = LoadMaterialTexture(src, aiTextureType_HEIGHT, directory, false, cache); // OBJ: map_Bump
        }
        aiColor3D color;
        if (src->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS) {
            m.diffuseColor = glm::vec3(color.r, color.g, color.b);
        }
        if (src->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS) {
            m.specularColor = glm::vec3(color.r, color.g, color.b);
        }
        float shininess = 0.0f;
        if (src->Get(AI_MATKEY_SHININESS, shininess) == AI_SUCCESS && shininess > 0.0f) {
            m.shininess = shininess;
        }
        materials.push_back(std::move(m));
    }

    boundsMin = glm::vec3(std::numeric_limits<float>::max());
    boundsMax = glm::vec3(std::numeric_limits<float>::lowest());

    // aiProcess_PreTransformVertices aplica transformarile nodurilor, deci putem
    // parcurge direct lista de mesh-uri.
    for (unsigned int i = 0; i < scene->mNumMeshes; ++i) {
        const aiMesh* src = scene->mMeshes[i];
        MeshData data;
        data.vertices.resize(src->mNumVertices);
        for (unsigned int v = 0; v < src->mNumVertices; ++v) {
            Vertex& dst = data.vertices[v];
            dst.position = glm::vec3(src->mVertices[v].x, src->mVertices[v].y, src->mVertices[v].z);
            if (src->HasNormals()) {
                dst.normal = glm::vec3(src->mNormals[v].x, src->mNormals[v].y, src->mNormals[v].z);
            }
            if (src->HasTextureCoords(0)) {
                dst.texCoords = glm::vec2(src->mTextureCoords[0][v].x, src->mTextureCoords[0][v].y);
            }
            if (src->HasTangentsAndBitangents()) {
                dst.tangent = glm::vec3(src->mTangents[v].x, src->mTangents[v].y, src->mTangents[v].z);
            }
            if (src->HasVertexColors(0)) {
                const aiColor4D& c = src->mColors[0][v];
                dst.color = glm::vec4(c.r, c.g, c.b, c.a);
            }
            boundsMin = glm::min(boundsMin, dst.position);
            boundsMax = glm::max(boundsMax, dst.position);
        }
        data.indices.reserve(static_cast<std::size_t>(src->mNumFaces) * 3);
        for (unsigned int f = 0; f < src->mNumFaces; ++f) {
            const aiFace& face = src->mFaces[f];
            for (unsigned int k = 0; k < face.mNumIndices; ++k) {
                data.indices.push_back(face.mIndices[k]);
            }
        }
        parts.push_back(Part{Mesh(data), src->mMaterialIndex});
    }

    log::Info("Model {}: {} mesh-uri, {} materiale", path, parts.size(), materials.size());
}

void Model::Draw(const gl::Shader& shader) const
{
    shader.Use();
    for (const Part& part : parts) {
        const Material& m = materials[part.material];

        shader.Set("material.hasDiffuse", m.diffuse != nullptr);
        shader.Set("material.hasSpecular", m.specular != nullptr);
        shader.Set("material.hasNormal", m.normal != nullptr);
        shader.Set("material.diffuseColor", m.diffuseColor);
        shader.Set("material.specularColor", m.specularColor);
        shader.Set("material.shininess", m.shininess);
        shader.Set("material.diffuse", 0);
        shader.Set("material.specular", 1);
        shader.Set("material.normal", 2);

        if (m.diffuse) m.diffuse->Bind(0);
        if (m.specular) m.specular->Bind(1);
        if (m.normal) m.normal->Bind(2);

        part.mesh.Draw();
    }
}

} // namespace smmg
