#include "smmg/scene/Collision.h"

#include "smmg/scene/Camera.h"

#include <algorithm>
#include <cmath>

namespace smmg {

bool AABB::Contains(const glm::vec3& p) const
{
    return glm::all(glm::greaterThanEqual(p, min)) && glm::all(glm::lessThanEqual(p, max));
}

bool AABB::Overlaps(const AABB& o) const
{
    return glm::all(glm::lessThanEqual(min, o.max)) && glm::all(glm::greaterThanEqual(max, o.min));
}

AABB AABB::Transformed(const glm::mat4& m) const
{
    AABB out{glm::vec3(1e30f), glm::vec3(-1e30f)};
    for (int i = 0; i < 8; ++i) {
        const glm::vec3 corner((i & 1) ? max.x : min.x, (i & 2) ? max.y : min.y, (i & 4) ? max.z : min.z);
        const glm::vec3 p = glm::vec3(m * glm::vec4(corner, 1.0f));
        out.min = glm::min(out.min, p);
        out.max = glm::max(out.max, p);
    }
    return out;
}

bool Intersect(const Ray& ray, const AABB& box, float& t)
{
    float tMin = 0.0f;
    float tMax = 1e30f;
    for (int a = 0; a < 3; ++a) {
        const float d = ray.direction[a];
        if (std::abs(d) < 1e-8f) {
            if (ray.origin[a] < box.min[a] || ray.origin[a] > box.max[a]) {
                return false;
            }
            continue;
        }
        float t0 = (box.min[a] - ray.origin[a]) / d;
        float t1 = (box.max[a] - ray.origin[a]) / d;
        if (t0 > t1) {
            std::swap(t0, t1);
        }
        tMin = std::max(tMin, t0);
        tMax = std::min(tMax, t1);
        if (tMin > tMax) {
            return false;
        }
    }
    t = tMin;
    return true;
}

bool Intersect(const Ray& ray, const Sphere& s, float& t)
{
    const glm::vec3 oc = ray.origin - s.center;
    const float b = glm::dot(oc, ray.direction);
    const float c = glm::dot(oc, oc) - s.radius * s.radius;
    const float disc = b * b - c;
    if (disc < 0.0f) {
        return false;
    }
    const float sq = std::sqrt(disc);
    float t0 = -b - sq;
    if (t0 < 0.0f) {
        t0 = -b + sq;
    }
    if (t0 < 0.0f) {
        return false;
    }
    t = t0;
    return true;
}

bool IntersectPlane(const Ray& ray, const glm::vec3& p, const glm::vec3& n, float& t)
{
    const float denom = glm::dot(n, ray.direction);
    if (std::abs(denom) < 1e-8f) {
        return false;
    }
    t = glm::dot(p - ray.origin, n) / denom;
    return t >= 0.0f;
}

bool Overlaps(const Sphere& s, const AABB& box)
{
    const glm::vec3 closest = glm::clamp(s.center, box.min, box.max);
    const glm::vec3 d = s.center - closest;
    return glm::dot(d, d) <= s.radius * s.radius;
}

glm::vec3 PushOut(const Sphere& s, const AABB& box)
{
    const glm::vec3 closest = glm::clamp(s.center, box.min, box.max);
    const glm::vec3 d = s.center - closest;
    const float dist2 = glm::dot(d, d);
    if (dist2 > s.radius * s.radius) {
        return glm::vec3(0.0f);
    }
    if (dist2 > 1e-10f) {
        const float dist = std::sqrt(dist2);
        return d / dist * (s.radius - dist);
    }
    // Centrul este in interiorul cutiei: iesim pe fata cea mai apropiata.
    const glm::vec3 toMin = s.center - box.min;
    const glm::vec3 toMax = box.max - s.center;
    glm::vec3 push(0.0f);
    float best = 1e30f;
    for (int a = 0; a < 3; ++a) {
        if (toMin[a] < best) {
            best = toMin[a];
            push = glm::vec3(0.0f);
            push[a] = -(toMin[a] + s.radius);
        }
        if (toMax[a] < best) {
            best = toMax[a];
            push = glm::vec3(0.0f);
            push[a] = toMax[a] + s.radius;
        }
    }
    return push;
}

Ray ScreenRay(const Camera& camera, float aspectRatio, glm::vec2 pixel, glm::vec2 viewportSize)
{
    const glm::vec2 ndc(2.0f * pixel.x / viewportSize.x - 1.0f, 1.0f - 2.0f * pixel.y / viewportSize.y);
    const glm::mat4 inv = glm::inverse(camera.ProjectionMatrix(aspectRatio) * camera.ViewMatrix());
    glm::vec4 nearP = inv * glm::vec4(ndc, -1.0f, 1.0f);
    glm::vec4 farP = inv * glm::vec4(ndc, 1.0f, 1.0f);
    nearP /= nearP.w;
    farP /= farP.w;
    return {glm::vec3(nearP), glm::normalize(glm::vec3(farP - nearP))};
}

} // namespace smmg
