#include "smmg/fx/Sky.h"

#include "smmg/core/Paths.h"

#include <glad/gl.h>
#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <cmath>

namespace smmg::fx {

namespace {

glm::vec3 Mix3(const glm::vec3& a, const glm::vec3& b, float t)
{
    return a + (b - a) * std::clamp(t, 0.0f, 1.0f);
}

float Smooth(float e0, float e1, float x)
{
    const float t = std::clamp((x - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Directia spre un astru cu declinatia 'decl' si unghiul orar 'hourAngle' (radiani), la latitudinea 'lat'.
glm::vec3 CelestialDirection(float lat, float decl, float hourAngle)
{
    const float east = -std::cos(decl) * std::sin(hourAngle);
    const float north = std::cos(lat) * std::sin(decl) - std::sin(lat) * std::cos(decl) * std::cos(hourAngle);
    const float up = std::sin(lat) * std::sin(decl) + std::cos(lat) * std::cos(decl) * std::cos(hourAngle);
    return glm::normalize(glm::vec3(east, up, -north));
}

} // namespace

const SkyState& DayNightCycle::Update(float deltaTime)
{
    hours = std::fmod(hours + speed * deltaTime + 24.0f, 24.0f);
    return Recompute();
}

const SkyState& DayNightCycle::Recompute()
{
    const float lat = glm::radians(latitude);
    const float decl = glm::radians(23.44f) * std::sin(glm::two_pi<float>() * (284.0f + dayOfYear) / 365.0f);
    const float hourAngle = glm::radians(15.0f * (hours - 12.0f));

    SkyState& s = state;
    s.hours = hours;
    s.sunDirection = CelestialDirection(lat, decl, hourAngle);
    // Luna, simplificat: aproape opusa soarelui (luna plina), pe o declinatie opusa.
    s.moonDirection = CelestialDirection(lat, -decl, hourAngle + glm::pi<float>());
    s.sunElevation = glm::degrees(std::asin(std::clamp(s.sunDirection.y, -1.0f, 1.0f)));

    const float el = s.sunElevation;
    const float day = Smooth(-4.0f, 12.0f, el);      // 0 noaptea, 1 ziua
    const float golden = Smooth(-6.0f, 2.0f, el) * (1.0f - Smooth(2.0f, 16.0f, el)); // apus / rasarit
    s.night = 1.0f - Smooth(-8.0f, 2.0f, el);
    s.starVisibility = 1.0f - Smooth(-14.0f, -3.0f, el);

    const glm::vec3 dayZenith(0.22f, 0.42f, 0.82f), dayHorizon(0.66f, 0.8f, 0.95f);
    const glm::vec3 duskZenith(0.16f, 0.2f, 0.42f), duskHorizon(0.98f, 0.55f, 0.3f);
    const glm::vec3 nightZenith(0.008f, 0.012f, 0.035f), nightHorizon(0.03f, 0.04f, 0.08f);
    s.zenithColor = Mix3(Mix3(nightZenith, dayZenith, day), duskZenith, golden * 0.6f);
    s.horizonColor = Mix3(Mix3(nightHorizon, dayHorizon, day), duskHorizon, golden);
    s.fogColor = s.horizonColor;

    const glm::vec3 sunNoon(1.0f, 0.97f, 0.9f), sunLow(1.0f, 0.55f, 0.28f);
    const glm::vec3 sunColor = Mix3(sunLow, sunNoon, Smooth(0.0f, 25.0f, el)) * Smooth(-3.0f, 3.0f, el);
    const glm::vec3 moonColor(0.16f, 0.19f, 0.27f);
    if (el > -3.0f) {
        s.lightDirection = s.sunDirection.y > 0.02f ? s.sunDirection
                                                    : glm::normalize(glm::vec3(s.sunDirection.x, 0.02f, s.sunDirection.z));
        s.lightColor = glm::max(sunColor, moonColor * s.night);
    } else {
        s.lightDirection = s.moonDirection.y > 0.05f ? s.moonDirection : glm::normalize(glm::vec3(0.3f, 0.8f, 0.2f));
        s.lightColor = moonColor;
    }
    s.ambient = Mix3(glm::vec3(0.035f, 0.04f, 0.06f), glm::vec3(0.32f, 0.34f, 0.38f), day) +
                golden * glm::vec3(0.06f, 0.03f, 0.0f);
    return s;
}

SkyRenderer::SkyRenderer()
    : shader(std::make_unique<gl::Shader>(paths::Resource("shaders/kit/sky.vert"), paths::Resource("shaders/kit/sky.frag")))
{
}

void SkyRenderer::Draw(const SkyState& sky, const glm::mat4& view, const glm::mat4& projection, float timeSeconds) const
{
    const glm::mat4 rotationOnly = glm::mat4(glm::mat3(view));
    GLboolean depthMask = GL_TRUE;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
    GLint depthFunc = GL_LESS;
    glGetIntegerv(GL_DEPTH_FUNC, &depthFunc);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);

    shader->Use();
    shader->Set("uInvViewProj", glm::inverse(projection * rotationOnly));
    shader->Set("uSunDir", sky.sunDirection);
    shader->Set("uMoonDir", sky.moonDirection);
    shader->Set("uZenith", sky.zenithColor);
    shader->Set("uHorizon", sky.horizonColor);
    shader->Set("uStars", sky.starVisibility);
    shader->Set("uTime", timeSeconds);
    vao.Bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);
    gl::VertexArray::Unbind();

    glDepthMask(depthMask);
    glDepthFunc(static_cast<GLenum>(depthFunc));
}

} // namespace smmg::fx
