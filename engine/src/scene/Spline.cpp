#include "smmg/scene/Spline.h"

#include <algorithm>
#include <cmath>

namespace smmg {

Spline::Spline(std::vector<glm::vec3> controlPoints, bool isClosed, int samplesPerSegment)
    : points(std::move(controlPoints)), closed(isClosed), samples(std::max(samplesPerSegment, 2))
{
    if (Empty()) {
        return;
    }
    const int segments = closed ? static_cast<int>(points.size()) : static_cast<int>(points.size()) - 1;
    cumulative.reserve(static_cast<std::size_t>(segments) * samples + 1);
    cumulative.push_back(0.0f);
    glm::vec3 prev = Evaluate(0, 0.0f);
    for (int seg = 0; seg < segments; ++seg) {
        for (int i = 1; i <= samples; ++i) {
            const glm::vec3 p = Evaluate(seg, static_cast<float>(i) / samples);
            totalLength += glm::length(p - prev);
            cumulative.push_back(totalLength);
            prev = p;
        }
    }
}

glm::vec3 Spline::Evaluate(int segment, float t) const
{
    const int n = static_cast<int>(points.size());
    auto at = [&](int i) {
        if (closed) {
            return points[static_cast<std::size_t>(((i % n) + n) % n)];
        }
        return points[static_cast<std::size_t>(std::clamp(i, 0, n - 1))];
    };
    const glm::vec3 p0 = at(segment - 1);
    const glm::vec3 p1 = at(segment);
    const glm::vec3 p2 = at(segment + 1);
    const glm::vec3 p3 = at(segment + 2);
    const float t2 = t * t;
    const float t3 = t2 * t;
    return 0.5f * ((2.0f * p1) + (-p0 + p2) * t + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 +
                   (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
}

float Spline::Wrap(float s) const
{
    if (closed && totalLength > 0.0f) {
        s = std::fmod(s, totalLength);
        return s < 0.0f ? s + totalLength : s;
    }
    return std::clamp(s, 0.0f, totalLength);
}

float Spline::ParameterAt(float s, int& segment) const
{
    s = Wrap(s);
    const auto it = std::upper_bound(cumulative.begin(), cumulative.end(), s);
    std::size_t i = static_cast<std::size_t>(std::max<std::ptrdiff_t>(it - cumulative.begin(), 1));
    i = std::min(i, cumulative.size() - 1);
    const float a = cumulative[i - 1];
    const float b = cumulative[i];
    const float f = b > a ? (s - a) / (b - a) : 0.0f;
    const std::size_t sample = i - 1;
    segment = static_cast<int>(sample / samples);
    return (static_cast<float>(sample % samples) + f) / samples;
}

glm::vec3 Spline::PositionAt(float s) const
{
    if (Empty()) {
        return points.empty() ? glm::vec3(0.0f) : points.front();
    }
    int segment = 0;
    const float t = ParameterAt(s, segment);
    return Evaluate(segment, t);
}

glm::vec3 Spline::TangentAt(float s) const
{
    if (Empty()) {
        return {0.0f, 0.0f, 1.0f};
    }
    const float ds = std::max(totalLength * 1e-4f, 0.01f);
    float a = s - ds;
    float b = s + ds;
    if (!closed) {
        a = std::max(a, 0.0f);
        b = std::min(b, totalLength);
    }
    const glm::vec3 d = PositionAt(b) - PositionAt(a);
    const float len = glm::length(d);
    return len > 0.0f ? d / len : glm::vec3(0.0f, 0.0f, 1.0f);
}

glm::mat4 Spline::FrameAt(float s, const glm::vec3& up) const
{
    const glm::vec3 z = TangentAt(s);
    glm::vec3 x = glm::cross(up, z);
    if (glm::length(x) < 1e-5f) {
        x = glm::cross(glm::vec3(1.0f, 0.0f, 0.0f), z);
    }
    x = glm::normalize(x);
    const glm::vec3 y = glm::cross(z, x);
    glm::mat4 m(1.0f);
    m[0] = glm::vec4(x, 0.0f);
    m[1] = glm::vec4(y, 0.0f);
    m[2] = glm::vec4(z, 0.0f);
    m[3] = glm::vec4(PositionAt(s), 1.0f);
    return m;
}

std::vector<glm::vec3> Spline::Sample(float spacing) const
{
    std::vector<glm::vec3> out;
    if (Empty() || spacing <= 0.0f) {
        return out;
    }
    const int count = static_cast<int>(std::floor(totalLength / spacing));
    for (int i = 0; i <= count; ++i) {
        out.push_back(PositionAt(i * spacing));
    }
    if (!closed && totalLength - count * spacing > 1e-3f) {
        out.push_back(PositionAt(totalLength));
    }
    return out;
}

float Spline::ClosestDistance(const glm::vec3& p) const
{
    if (Empty()) {
        return 0.0f;
    }
    float best = 0.0f;
    float bestD = 1e30f;
    const int steps = static_cast<int>(cumulative.size()) - 1;
    for (int i = 0; i <= steps; ++i) {
        const float s = cumulative[static_cast<std::size_t>(i)];
        const float d = glm::length(PositionAt(s) - p);
        if (d < bestD) {
            bestD = d;
            best = s;
        }
    }
    return best;
}

} // namespace smmg
