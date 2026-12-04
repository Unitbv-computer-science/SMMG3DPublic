#include "smmg/geo/HeightField.h"

#include "smmg/gl/Texture.h"

#include <algorithm>
#include <cmath>

namespace smmg::geo {

float HeightField::At(int column, int row) const
{
    column = std::clamp(column, 0, columns - 1);
    row = std::clamp(row, 0, rows - 1);
    return heights[static_cast<std::size_t>(row) * columns + column];
}

glm::vec2 HeightField::SamplePosition(int column, int row) const
{
    return {-0.5f * Width() + column * cellSize, -0.5f * Depth() + row * cellSize};
}

bool HeightField::Contains(float x, float z) const
{
    return std::abs(x) <= 0.5f * Width() && std::abs(z) <= 0.5f * Depth();
}

float HeightField::HeightAt(float x, float z) const
{
    if (Empty()) {
        return 0.0f;
    }
    const float gx = std::clamp((x + 0.5f * Width()) / cellSize, 0.0f, static_cast<float>(columns - 1));
    const float gz = std::clamp((z + 0.5f * Depth()) / cellSize, 0.0f, static_cast<float>(rows - 1));
    const int c = std::min(static_cast<int>(gx), columns - 2 < 0 ? 0 : columns - 2);
    const int r = std::min(static_cast<int>(gz), rows - 2 < 0 ? 0 : rows - 2);
    const float fx = gx - c;
    const float fz = gz - r;
    const float top = glm::mix(At(c, r), At(c + 1, r), fx);
    const float bottom = glm::mix(At(c, r + 1), At(c + 1, r + 1), fx);
    return glm::mix(top, bottom, fz);
}

glm::vec3 HeightField::NormalAt(float x, float z) const
{
    const float d = cellSize;
    const float hl = HeightAt(x - d, z);
    const float hr = HeightAt(x + d, z);
    const float hd = HeightAt(x, z - d);
    const float hu = HeightAt(x, z + d);
    return glm::normalize(glm::vec3(hl - hr, 2.0f * d, hd - hu));
}

bool HeightField::Raycast(const glm::vec3& origin, const glm::vec3& direction, float maxDistance, glm::vec3& hit,
                          float step) const
{
    if (Empty()) {
        return false;
    }
    const glm::vec3 dir = glm::normalize(direction);
    if (step <= 0.0f) {
        step = 0.5f * cellSize;
    }
    float prevT = 0.0f;
    bool prevAbove = origin.y > HeightAt(origin.x, origin.z);
    for (float t = step; t <= maxDistance; t += step) {
        const glm::vec3 p = origin + dir * t;
        const bool above = p.y > HeightAt(p.x, p.z);
        if (prevAbove && !above) {
            float a = prevT;
            float b = t;
            for (int i = 0; i < 16; ++i) { // injumatatirea intervalului
                const float m = 0.5f * (a + b);
                const glm::vec3 q = origin + dir * m;
                (q.y > HeightAt(q.x, q.z) ? a : b) = m;
            }
            hit = origin + dir * b;
            hit.y = HeightAt(hit.x, hit.z);
            return true;
        }
        prevAbove = above;
        prevT = t;
    }
    return false;
}

float HeightField::MinHeight() const
{
    return heights.empty() ? 0.0f : *std::min_element(heights.begin(), heights.end());
}

float HeightField::MaxHeight() const
{
    return heights.empty() ? 0.0f : *std::max_element(heights.begin(), heights.end());
}

HeightField HeightField::Downsampled(int step) const
{
    step = std::max(step, 1);
    HeightField out;
    out.columns = (columns - 1) / step + 1;
    out.rows = (rows - 1) / step + 1;
    out.cellSize = cellSize * step;
    out.heights.resize(static_cast<std::size_t>(out.columns) * out.rows);
    for (int r = 0; r < out.rows; ++r) {
        for (int c = 0; c < out.columns; ++c) {
            out.Ref(c, r) = At(c * step, r * step);
        }
    }
    return out;
}

HeightField HeightField::FromImage(const gl::Image& image, float cellSize, float heightScale)
{
    HeightField out;
    out.columns = image.width;
    out.rows = image.height;
    out.cellSize = cellSize;
    out.heights.resize(static_cast<std::size_t>(image.width) * image.height);
    for (int r = 0; r < image.height; ++r) {
        for (int c = 0; c < image.width; ++c) {
            out.Ref(c, r) = image.At(c, r) * heightScale;
        }
    }
    return out;
}

} // namespace smmg::geo
