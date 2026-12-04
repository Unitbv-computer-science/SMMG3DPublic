// Forme suplimentare pentru GeometryGenerator.h: cilindri, conuri, corpuri de rotatie, tuburi, benzi,
// prisme si terenuri.
#include "smmg/geo/HeightField.h"
#include "smmg/renderer/GeometryGenerator.h"

#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <cmath>

namespace smmg::geometry {

namespace {

// Indicii pentru o grila de (rows + 1) x (columns + 1) varfuri. 'flip' inverseaza sensul triunghiurilor.
void AddGrid(MeshData& data, unsigned int columns, unsigned int rows, std::uint32_t base, bool flip = false)
{
    const unsigned int stride = columns + 1;
    for (unsigned int i = 0; i < rows; ++i) {
        for (unsigned int j = 0; j < columns; ++j) {
            const std::uint32_t a = base + i * stride + j;
            const std::uint32_t b = a + stride;
            if (flip) {
                data.indices.insert(data.indices.end(), {a, a + 1, b, b, a + 1, b + 1});
            } else {
                data.indices.insert(data.indices.end(), {a, b, a + 1, a + 1, b, b + 1});
            }
        }
    }
}

void AddCap(MeshData& data, float radius, float y, unsigned int slices, bool up)
{
    const auto center = static_cast<std::uint32_t>(data.vertices.size());
    Vertex c;
    c.position = {0.0f, y, 0.0f};
    c.normal = {0.0f, up ? 1.0f : -1.0f, 0.0f};
    c.texCoords = {0.5f, 0.5f};
    data.vertices.push_back(c);
    for (unsigned int j = 0; j <= slices; ++j) {
        const float a = glm::two_pi<float>() * j / slices;
        Vertex v;
        v.position = {radius * std::cos(a), y, radius * std::sin(a)};
        v.normal = c.normal;
        v.texCoords = {0.5f + 0.5f * std::cos(a), 0.5f + 0.5f * std::sin(a)};
        data.vertices.push_back(v);
    }
    for (unsigned int j = 0; j < slices; ++j) {
        const std::uint32_t a = center + 1 + j;
        if (up) {
            data.indices.insert(data.indices.end(), {center, a + 1, a});
        } else {
            data.indices.insert(data.indices.end(), {center, a, a + 1});
        }
    }
}

float SignedArea(const std::vector<glm::vec2>& poly)
{
    float area = 0.0f;
    for (std::size_t i = 0; i < poly.size(); ++i) {
        const glm::vec2& a = poly[i];
        const glm::vec2& b = poly[(i + 1) % poly.size()];
        area += a.x * b.y - b.x * a.y;
    }
    return 0.5f * area;
}

bool PointInTriangle(const glm::vec2& p, const glm::vec2& a, const glm::vec2& b, const glm::vec2& c)
{
    auto cross = [](const glm::vec2& u, const glm::vec2& v) { return u.x * v.y - u.y * v.x; };
    const float d1 = cross(b - a, p - a);
    const float d2 = cross(c - b, p - b);
    const float d3 = cross(a - c, p - c);
    return (d1 >= 0 && d2 >= 0 && d3 >= 0) || (d1 <= 0 && d2 <= 0 && d3 <= 0);
}

// Ear clipping pentru un poligon cu varfurile in sens trigonometric (aria cu semn pozitiva).
std::vector<std::uint32_t> Triangulate(const std::vector<glm::vec2>& poly)
{
    std::vector<std::uint32_t> result;
    std::vector<std::uint32_t> idx(poly.size());
    for (std::size_t i = 0; i < idx.size(); ++i) {
        idx[i] = static_cast<std::uint32_t>(i);
    }
    std::size_t guard = 0;
    while (idx.size() > 3 && guard++ < poly.size() * poly.size()) {
        bool clipped = false;
        for (std::size_t i = 0; i < idx.size(); ++i) {
            const std::uint32_t ia = idx[(i + idx.size() - 1) % idx.size()];
            const std::uint32_t ib = idx[i];
            const std::uint32_t ic = idx[(i + 1) % idx.size()];
            const glm::vec2 &a = poly[ia], &b = poly[ib], &c = poly[ic];
            const float cr = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
            if (cr <= 0.0f) {
                continue; // varf concav
            }
            bool inside = false;
            for (std::uint32_t k : idx) {
                if (k != ia && k != ib && k != ic && PointInTriangle(poly[k], a, b, c)) {
                    inside = true;
                    break;
                }
            }
            if (inside) {
                continue;
            }
            result.insert(result.end(), {ia, ib, ic});
            idx.erase(idx.begin() + static_cast<std::ptrdiff_t>(i));
            clipped = true;
            break;
        }
        if (!clipped) {
            break; // poligon degenerat: ne oprim
        }
    }
    if (idx.size() == 3) {
        result.insert(result.end(), {idx[0], idx[1], idx[2]});
    }
    return result;
}

// Un reper (dreapta, sus) perpendicular pe directia data, cat mai aproape de 'up'.
void Frame(const glm::vec3& dir, const glm::vec3& up, glm::vec3& right, glm::vec3& normal)
{
    right = glm::cross(dir, up);
    if (glm::length(right) < 1e-5f) {
        right = glm::cross(dir, glm::vec3(1.0f, 0.0f, 0.0f));
    }
    right = glm::normalize(right);
    normal = glm::normalize(glm::cross(right, dir));
}

glm::vec3 PathDirection(const std::vector<glm::vec3>& path, std::size_t i)
{
    const glm::vec3 a = path[i == 0 ? 0 : i - 1];
    const glm::vec3 b = path[std::min(i + 1, path.size() - 1)];
    const glm::vec3 d = b - a;
    return glm::length(d) > 0.0f ? glm::normalize(d) : glm::vec3(0.0f, 0.0f, 1.0f);
}

} // namespace

MeshData Cylinder(float radius, float height, unsigned int slices, bool caps)
{
    MeshData data;
    const float h = 0.5f * height;
    for (unsigned int i = 0; i <= 1; ++i) {
        for (unsigned int j = 0; j <= slices; ++j) {
            const float a = glm::two_pi<float>() * j / slices;
            Vertex v;
            v.normal = {std::cos(a), 0.0f, std::sin(a)};
            v.position = glm::vec3(radius * v.normal.x, i == 0 ? h : -h, radius * v.normal.z);
            v.texCoords = {static_cast<float>(j) / slices, i == 0 ? 1.0f : 0.0f};
            v.tangent = {-std::sin(a), 0.0f, std::cos(a)};
            data.vertices.push_back(v);
        }
    }
    AddGrid(data, slices, 1, 0, true);
    if (caps) {
        AddCap(data, radius, h, slices, true);
        AddCap(data, radius, -h, slices, false);
    }
    return data;
}

MeshData Cone(float radius, float height, unsigned int slices)
{
    MeshData data = Lathe({{0.0f, 0.5f * height}, {radius, -0.5f * height}}, slices);
    AddCap(data, radius, -0.5f * height, slices, false);
    return data;
}

MeshData Torus(float R, float r, unsigned int slices, unsigned int sides)
{
    MeshData data;
    for (unsigned int i = 0; i <= slices; ++i) {
        const float u = glm::two_pi<float>() * i / slices;
        const glm::vec3 center(R * std::cos(u), 0.0f, R * std::sin(u));
        for (unsigned int j = 0; j <= sides; ++j) {
            const float v = glm::two_pi<float>() * j / sides;
            Vertex vert;
            vert.normal = glm::vec3(std::cos(v) * std::cos(u), std::sin(v), std::cos(v) * std::sin(u));
            vert.position = center + r * vert.normal;
            vert.texCoords = {static_cast<float>(i) / slices, static_cast<float>(j) / sides};
            vert.tangent = {-std::sin(u), 0.0f, std::cos(u)};
            data.vertices.push_back(vert);
        }
    }
    AddGrid(data, sides, slices, 0, true);
    return data;
}

MeshData Disk(float radius, unsigned int slices)
{
    MeshData data;
    AddCap(data, radius, 0.0f, slices, true);
    return data;
}

MeshData Lathe(const std::vector<glm::vec2>& profile, unsigned int slices)
{
    MeshData data;
    if (profile.size() < 2) {
        return data;
    }
    // Lungimea profilului, pentru coordonata v.
    std::vector<float> len(profile.size(), 0.0f);
    for (std::size_t i = 1; i < profile.size(); ++i) {
        len[i] = len[i - 1] + glm::length(profile[i] - profile[i - 1]);
    }
    for (std::size_t i = 0; i < profile.size(); ++i) {
        // Normala profilului (in planul raza-y), din vecini; profilul merge de sus in jos.
        const glm::vec2 a = profile[i == 0 ? 0 : i - 1];
        const glm::vec2 b = profile[std::min(i + 1, profile.size() - 1)];
        glm::vec2 t = b - a;
        t = glm::length(t) > 0.0f ? glm::normalize(t) : glm::vec2(0.0f, -1.0f);
        const glm::vec2 n2(-t.y, t.x); // perpendiculara spre exterior pentru un profil descendent
        for (unsigned int j = 0; j <= slices; ++j) {
            const float ang = glm::two_pi<float>() * j / slices;
            const float c = std::cos(ang);
            const float s = std::sin(ang);
            Vertex v;
            v.position = {profile[i].x * c, profile[i].y, profile[i].x * s};
            v.normal = glm::normalize(glm::vec3(n2.x * c, n2.y, n2.x * s));
            v.texCoords = {static_cast<float>(j) / slices, 1.0f - len[i] / std::max(len.back(), 1e-6f)};
            v.tangent = {-s, 0.0f, c};
            data.vertices.push_back(v);
        }
    }
    AddGrid(data, slices, static_cast<unsigned int>(profile.size() - 1), 0, true);
    return data;
}

MeshData Tube(const std::vector<glm::vec3>& path, float radius, unsigned int sides, const glm::vec3& up)
{
    MeshData data;
    if (path.size() < 2) {
        return data;
    }
    float along = 0.0f;
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i > 0) {
            along += glm::length(path[i] - path[i - 1]);
        }
        const glm::vec3 dir = PathDirection(path, i);
        glm::vec3 right;
        glm::vec3 normal;
        Frame(dir, up, right, normal);
        for (unsigned int j = 0; j <= sides; ++j) {
            const float a = glm::two_pi<float>() * j / sides;
            Vertex v;
            v.normal = std::cos(a) * right + std::sin(a) * normal;
            v.position = path[i] + radius * v.normal;
            v.texCoords = {static_cast<float>(j) / sides, along / (glm::two_pi<float>() * radius)};
            v.tangent = dir;
            data.vertices.push_back(v);
        }
    }
    const unsigned int stride = sides + 1;
    for (unsigned int i = 0; i + 1 < path.size(); ++i) {
        for (unsigned int j = 0; j < sides; ++j) {
            const std::uint32_t a = i * stride + j;
            const std::uint32_t b = a + stride;
            data.indices.insert(data.indices.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
    }
    return data;
}

MeshData Ribbon(const std::vector<glm::vec3>& path, float width, float uvLength, const glm::vec3& up)
{
    MeshData data;
    if (path.size() < 2) {
        return data;
    }
    float along = 0.0f;
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i > 0) {
            along += glm::length(path[i] - path[i - 1]);
        }
        const glm::vec3 dir = PathDirection(path, i);
        glm::vec3 right;
        glm::vec3 normal;
        Frame(dir, up, right, normal);
        for (int side = 0; side < 2; ++side) {
            Vertex v;
            v.position = path[i] + right * (side == 0 ? -0.5f * width : 0.5f * width);
            v.normal = normal;
            v.texCoords = {static_cast<float>(side), along / uvLength};
            v.tangent = right;
            data.vertices.push_back(v);
        }
    }
    for (std::uint32_t i = 0; i + 1 < path.size(); ++i) {
        const std::uint32_t a = 2 * i;
        data.indices.insert(data.indices.end(), {a, a + 1, a + 2, a + 1, a + 3, a + 2});
    }
    return data;
}

MeshData Extrude(const std::vector<glm::vec2>& polygonIn, float height, bool top, bool bottom)
{
    MeshData data;
    if (polygonIn.size() < 3) {
        return data;
    }
    std::vector<glm::vec2> poly = polygonIn;
    if (glm::length(poly.front() - poly.back()) < 1e-6f) {
        poly.pop_back(); // inelele GeoJSON repeta primul punct la final
    }
    // In planul XZ privit de sus (Y in sus), sensul "trigonometric" pentru (x, z) inseamna arie negativa.
    // Lucram cu (x, -z) ca sa avem aria pozitiva pentru triangulare.
    std::vector<glm::vec2> flat(poly.size());
    for (std::size_t i = 0; i < poly.size(); ++i) {
        flat[i] = {poly[i].x, -poly[i].y};
    }
    if (SignedArea(flat) < 0.0f) {
        std::reverse(poly.begin(), poly.end());
        std::reverse(flat.begin(), flat.end());
    }
    const std::size_t n = poly.size();
    // Peretii: cate un dreptunghi pe fiecare latura, cu normale proprii (muchii ascutite).
    float along = 0.0f;
    for (std::size_t i = 0; i < n; ++i) {
        const glm::vec2 a = poly[i];
        const glm::vec2 b = poly[(i + 1) % n];
        const glm::vec2 e = b - a;
        const float len = glm::length(e);
        if (len < 1e-6f) {
            continue;
        }
        const glm::vec3 normal = glm::normalize(glm::vec3(-e.y, 0.0f, e.x));
        const auto base = static_cast<std::uint32_t>(data.vertices.size());
        const glm::vec3 pts[4] = {{a.x, 0.0f, a.y}, {b.x, 0.0f, b.y}, {b.x, height, b.y}, {a.x, height, a.y}};
        const glm::vec2 uvs[4] = {{along, 0.0f}, {along + len, 0.0f}, {along + len, height}, {along, height}};
        for (int k = 0; k < 4; ++k) {
            Vertex v;
            v.position = pts[k];
            v.normal = normal;
            v.texCoords = uvs[k];
            v.tangent = glm::normalize(glm::vec3(e.x, 0.0f, e.y));
            data.vertices.push_back(v);
        }
        data.indices.insert(data.indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        along += len;
    }
    const std::vector<std::uint32_t> tris = Triangulate(flat);
    auto addFace = [&](float y, bool up) {
        const auto base = static_cast<std::uint32_t>(data.vertices.size());
        for (const glm::vec2& p : poly) {
            Vertex v;
            v.position = {p.x, y, p.y};
            v.normal = {0.0f, up ? 1.0f : -1.0f, 0.0f};
            v.texCoords = p;
            data.vertices.push_back(v);
        }
        for (std::size_t k = 0; k + 2 < tris.size(); k += 3) {
            if (up) {
                data.indices.insert(data.indices.end(), {base + tris[k], base + tris[k + 1], base + tris[k + 2]});
            } else {
                data.indices.insert(data.indices.end(), {base + tris[k], base + tris[k + 2], base + tris[k + 1]});
            }
        }
    };
    if (top) {
        addFace(height, true);
    }
    if (bottom) {
        addFace(0.0f, false);
    }
    return data;
}

MeshData Terrain(const geo::HeightField& field, int step)
{
    MeshData data;
    if (field.Empty()) {
        return data;
    }
    step = std::max(step, 1);
    const int cols = (field.columns - 1) / step + 1;
    const int rows = (field.rows - 1) / step + 1;
    data.vertices.reserve(static_cast<std::size_t>(cols) * rows);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const int fc = c * step;
            const int fr = r * step;
            const glm::vec2 xz = field.SamplePosition(fc, fr);
            Vertex v;
            v.position = {xz.x, field.At(fc, fr), xz.y};
            const float d = field.cellSize * step;
            const float hl = field.At(fc - step, fr);
            const float hr = field.At(fc + step, fr);
            const float hd = field.At(fc, fr - step);
            const float hu = field.At(fc, fr + step);
            v.normal = glm::normalize(glm::vec3(hl - hr, 2.0f * d, hd - hu));
            v.texCoords = {static_cast<float>(c) / (cols - 1), static_cast<float>(r) / (rows - 1)};
            v.tangent = glm::normalize(glm::vec3(2.0f * d, hr - hl, 0.0f));
            data.vertices.push_back(v);
        }
    }
    AddGrid(data, static_cast<unsigned int>(cols - 1), static_cast<unsigned int>(rows - 1), 0);
    return data;
}

} // namespace smmg::geometry
