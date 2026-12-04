#include "smmg/fx/Billboards.h"

#include "smmg/core/Paths.h"
#include "smmg/procedural/PerlinNoise.h"

#include <glad/gl.h>

#include <algorithm>
#include <cmath>

namespace smmg::fx {

namespace {

gl::Texture2D MakeTexture(int size, bool puff)
{
    gl::Texture2D tex(size, size, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE);
    std::vector<unsigned char> pixels(static_cast<std::size_t>(size) * size * 4);
    PerlinNoise noise(7);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const float u = (x + 0.5f) / size * 2.0f - 1.0f;
            const float v = (y + 0.5f) / size * 2.0f - 1.0f;
            const float r = std::sqrt(u * u + v * v);
            float a = std::clamp(1.0f - r, 0.0f, 1.0f);
            a = a * a * (3.0f - 2.0f * a);
            float shade = 1.0f;
            if (puff) {
                const float n = static_cast<float>(noise.Fbm(u * 2.5 + 10.0, v * 2.5 + 10.0, 4)); // [0, 1]
                a = std::clamp(a * (0.2f + 1.6f * n) - 0.08f, 0.0f, 1.0f);
                shade = std::clamp(0.78f + 0.22f * (-v) + 0.1f * n, 0.0f, 1.0f); // mai luminos sus
            }
            const std::size_t i = (static_cast<std::size_t>(y) * size + x) * 4;
            pixels[i + 0] = pixels[i + 1] = pixels[i + 2] = static_cast<unsigned char>(shade * 255.0f);
            pixels[i + 3] = static_cast<unsigned char>(a * 255.0f);
        }
    }
    glBindTexture(GL_TEXTURE_2D, tex.Id());
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size, size, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    tex.SetFilter(GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR);
    tex.SetWrap(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE);
    return tex;
}

} // namespace

BillboardBatch::BillboardBatch() : quad(GL_ARRAY_BUFFER), instances(GL_ARRAY_BUFFER)
{
    const float corners[] = {-0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f, -0.5f, 0.5f, 0.5f, -0.5f, 0.5f};
    vao.Bind();
    quad.SetData(corners, sizeof(corners), GL_STATIC_DRAW);
    vao.SetAttribute(0, 2, 2 * sizeof(float), 0);
    instances.SetData(nullptr, sizeof(Billboard), GL_DYNAMIC_DRAW);
    instances.Bind();
    const auto stride = static_cast<GLsizei>(sizeof(Billboard));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Billboard, position)));
    glVertexAttribDivisor(1, 1);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Billboard, color)));
    glVertexAttribDivisor(2, 1);
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Billboard, rotation)));
    glVertexAttribDivisor(3, 1);
    gl::VertexArray::Unbind();
    shader = std::make_unique<gl::Shader>(paths::Resource("shaders/kit/billboard.vert"),
                                          paths::Resource("shaders/kit/billboard.frag"));
}

void BillboardBatch::Draw(const std::vector<Billboard>& items, const glm::mat4& view, const glm::mat4& projection,
                          const gl::Texture2D& texture, BlendMode mode) const
{
    if (items.empty()) {
        return;
    }
    const std::size_t bytes = items.size() * sizeof(Billboard);
    if (instances.Size() < bytes) {
        instances.SetData(items.data(), bytes, GL_DYNAMIC_DRAW);
    } else {
        instances.SetSubData(items.data(), bytes);
    }
    GLboolean depthMask = GL_TRUE;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
    const GLboolean blend = glIsEnabled(GL_BLEND);
    const GLboolean cull = glIsEnabled(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    if (mode == BlendMode::Additive) {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    } else {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    glDepthMask(GL_FALSE);

    shader->Use();
    shader->Set("uView", view);
    shader->Set("uProjection", projection);
    shader->Set("uTexture", 0);
    texture.Bind(0);
    vao.Bind();
    glDrawArraysInstanced(GL_TRIANGLES, 0, 6, static_cast<GLsizei>(items.size()));
    gl::VertexArray::Unbind();

    glDepthMask(depthMask);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (!blend) {
        glDisable(GL_BLEND);
    }
    if (cull) {
        glEnable(GL_CULL_FACE);
    }
}

void BillboardBatch::SortBackToFront(std::vector<Billboard>& items, const glm::vec3& cameraPosition)
{
    std::sort(items.begin(), items.end(), [&](const Billboard& a, const Billboard& b) {
        const glm::vec3 da = a.position - cameraPosition;
        const glm::vec3 db = b.position - cameraPosition;
        return glm::dot(da, da) > glm::dot(db, db);
    });
}

const gl::Texture2D& BillboardBatch::SoftCircleTexture()
{
    static gl::Texture2D tex = MakeTexture(64, false);
    return tex;
}

const gl::Texture2D& BillboardBatch::PuffTexture()
{
    static gl::Texture2D tex = MakeTexture(128, true);
    return tex;
}

} // namespace smmg::fx
