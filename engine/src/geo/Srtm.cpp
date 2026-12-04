#include "smmg/geo/Srtm.h"

#include "smmg/core/Log.h"

#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>

namespace smmg::geo {

namespace {

constexpr double kEarthRadius = 6371000.0;

bool EndsWith(const std::string& s, const std::string& suffix)
{
    if (s.size() < suffix.size()) {
        return false;
    }
    return std::equal(suffix.rbegin(), suffix.rend(), s.rbegin(),
                      [](char a, char b) { return std::tolower(static_cast<unsigned char>(a)) == b; });
}

std::vector<char> ReadAll(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        return {};
    }
    return std::vector<char>((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

// Completeaza golurile (kSrtmVoid) cu media vecinilor valizi, in mai multe treceri.
void FillVoids(SrtmTile& tile)
{
    for (int pass = 0; pass < 64; ++pass) {
        bool any = false;
        std::vector<std::int16_t> next = tile.samples;
        for (int r = 0; r < tile.rows; ++r) {
            for (int c = 0; c < tile.columns; ++c) {
                const std::size_t i = static_cast<std::size_t>(r) * tile.columns + c;
                if (tile.samples[i] != kSrtmVoid) {
                    continue;
                }
                int sum = 0;
                int n = 0;
                for (int dr = -1; dr <= 1; ++dr) {
                    for (int dc = -1; dc <= 1; ++dc) {
                        const int rr = r + dr;
                        const int cc = c + dc;
                        if (rr < 0 || cc < 0 || rr >= tile.rows || cc >= tile.columns) {
                            continue;
                        }
                        const std::int16_t v = tile.samples[static_cast<std::size_t>(rr) * tile.columns + cc];
                        if (v != kSrtmVoid) {
                            sum += v;
                            ++n;
                        }
                    }
                }
                if (n > 0) {
                    next[i] = static_cast<std::int16_t>(sum / n);
                } else {
                    any = true;
                }
            }
        }
        tile.samples.swap(next);
        if (!any) {
            return;
        }
    }
    for (auto& v : tile.samples) { // ce a ramas (zone mari fara date) devine nivelul marii
        if (v == kSrtmVoid) {
            v = 0;
        }
    }
}

SrtmTile LoadHgt(const std::string& path)
{
    SrtmTile tile;
    const std::vector<char> bytes = ReadAll(path);
    const std::size_t count = bytes.size() / 2;
    const int side = static_cast<int>(std::lround(std::sqrt(static_cast<double>(count))));
    if (bytes.empty() || static_cast<std::size_t>(side) * side != count) {
        log::Error("SRTM: nu pot citi {} (fisier lipsa sau dimensiune neasteptata)", path);
        return tile;
    }
    // Coltul de sud-vest din numele fisierului: N45E025.hgt
    const std::string name = std::filesystem::path(path).stem().string();
    double lat = 0.0;
    double lon = 0.0;
    if (name.size() >= 7) {
        lat = std::stod(name.substr(1, 2)) * (std::toupper(static_cast<unsigned char>(name[0])) == 'S' ? -1 : 1);
        lon = std::stod(name.substr(4, 3)) * (std::toupper(static_cast<unsigned char>(name[3])) == 'W' ? -1 : 1);
    }
    tile.bounds = {lat, lon, lat + 1.0, lon + 1.0};
    tile.columns = side;
    tile.rows = side;
    tile.samples.resize(count);
    for (std::size_t i = 0; i < count; ++i) { // big-endian
        const auto hi = static_cast<unsigned char>(bytes[2 * i]);
        const auto lo = static_cast<unsigned char>(bytes[2 * i + 1]);
        tile.samples[i] = static_cast<std::int16_t>((hi << 8) | lo);
    }
    return tile;
}

SrtmTile LoadR16(const std::string& path)
{
    SrtmTile tile;
    const std::string meta = path.substr(0, path.size() - 4) + ".txt";
    std::ifstream in(meta);
    if (!in) {
        log::Error("SRTM: lipseste fisierul de descriere {}", meta);
        return tile;
    }
    std::map<std::string, double> values;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream ls(line);
        std::string key;
        double v = 0.0;
        if (ls >> key >> v) {
            values[key] = v;
        }
    }
    tile.columns = static_cast<int>(values["columns"]);
    tile.rows = static_cast<int>(values["rows"]);
    tile.bounds = {values["south"], values["west"], values["north"], values["east"]};
    const std::vector<char> bytes = ReadAll(path);
    const std::size_t count = static_cast<std::size_t>(tile.columns) * tile.rows;
    if (count == 0 || bytes.size() != count * 2) {
        log::Error("SRTM: {} nu are dimensiunea din {}", path, meta);
        return {};
    }
    tile.samples.resize(count);
    for (std::size_t i = 0; i < count; ++i) { // little-endian
        const auto lo = static_cast<unsigned char>(bytes[2 * i]);
        const auto hi = static_cast<unsigned char>(bytes[2 * i + 1]);
        tile.samples[i] = static_cast<std::int16_t>((hi << 8) | lo);
    }
    return tile;
}

} // namespace

std::int16_t SrtmTile::At(int column, int row) const
{
    column = std::clamp(column, 0, columns - 1);
    row = std::clamp(row, 0, rows - 1);
    return samples[static_cast<std::size_t>(row) * columns + column];
}

float SrtmTile::ElevationAt(double lat, double lon) const
{
    if (Empty()) {
        return 0.0f;
    }
    const double gx = (lon - bounds.west) / (bounds.east - bounds.west) * (columns - 1);
    const double gy = (bounds.north - lat) / (bounds.north - bounds.south) * (rows - 1);
    const int c = std::clamp(static_cast<int>(std::floor(gx)), 0, std::max(columns - 2, 0));
    const int r = std::clamp(static_cast<int>(std::floor(gy)), 0, std::max(rows - 2, 0));
    const float fx = static_cast<float>(std::clamp(gx - c, 0.0, 1.0));
    const float fy = static_cast<float>(std::clamp(gy - r, 0.0, 1.0));
    const float top = glm::mix(static_cast<float>(At(c, r)), static_cast<float>(At(c + 1, r)), fx);
    const float bottom = glm::mix(static_cast<float>(At(c, r + 1)), static_cast<float>(At(c + 1, r + 1)), fx);
    return glm::mix(top, bottom, fy);
}

SrtmTile LoadSrtm(const std::string& path)
{
    SrtmTile tile = EndsWith(path, ".r16") ? LoadR16(path) : LoadHgt(path);
    if (!tile.Empty()) {
        FillVoids(tile);
        log::Info("SRTM: {} ({} x {})", path, tile.columns, tile.rows);
    }
    return tile;
}

SrtmTile Crop(const SrtmTile& tile, const GeoBounds& b)
{
    SrtmTile out;
    if (tile.Empty()) {
        return out;
    }
    const double dLon = (tile.bounds.east - tile.bounds.west) / (tile.columns - 1);
    const double dLat = (tile.bounds.north - tile.bounds.south) / (tile.rows - 1);
    const int c0 = std::clamp(static_cast<int>(std::floor((b.west - tile.bounds.west) / dLon)), 0, tile.columns - 1);
    const int c1 = std::clamp(static_cast<int>(std::ceil((b.east - tile.bounds.west) / dLon)), 0, tile.columns - 1);
    const int r0 = std::clamp(static_cast<int>(std::floor((tile.bounds.north - b.north) / dLat)), 0, tile.rows - 1);
    const int r1 = std::clamp(static_cast<int>(std::ceil((tile.bounds.north - b.south) / dLat)), 0, tile.rows - 1);
    out.columns = c1 - c0 + 1;
    out.rows = r1 - r0 + 1;
    out.bounds = {tile.bounds.north - r1 * dLat, tile.bounds.west + c0 * dLon, tile.bounds.north - r0 * dLat,
                  tile.bounds.west + c1 * dLon};
    out.samples.reserve(static_cast<std::size_t>(out.columns) * out.rows);
    for (int r = r0; r <= r1; ++r) {
        for (int c = c0; c <= c1; ++c) {
            out.samples.push_back(tile.At(c, r));
        }
    }
    return out;
}

double MetersPerDegreeLat()
{
    return kEarthRadius * glm::pi<double>() / 180.0;
}

double MetersPerDegreeLon(double latitude)
{
    return MetersPerDegreeLat() * std::cos(glm::radians(latitude));
}

HeightField ToHeightField(const SrtmTile& tile, int step)
{
    HeightField field;
    if (tile.Empty()) {
        return field;
    }
    step = std::max(step, 1);
    const double lat = tile.bounds.Center().x;
    const double depthMeters = (tile.bounds.north - tile.bounds.south) * MetersPerDegreeLat();
    const double widthMeters = (tile.bounds.east - tile.bounds.west) * MetersPerDegreeLon(lat);
    const double cell = depthMeters / (tile.rows - 1) * step;
    field.cellSize = static_cast<float>(cell);
    field.rows = static_cast<int>(depthMeters / cell) + 1;
    field.columns = static_cast<int>(widthMeters / cell) + 1;
    field.heights.resize(static_cast<std::size_t>(field.columns) * field.rows);
    for (int r = 0; r < field.rows; ++r) {
        const double la = tile.bounds.north - (r * cell) / MetersPerDegreeLat();
        for (int c = 0; c < field.columns; ++c) {
            const double lo = tile.bounds.west + (c * cell) / MetersPerDegreeLon(lat);
            field.Ref(c, r) = tile.ElevationAt(la, lo);
        }
    }
    return field;
}

glm::vec2 GeoToLocal(double lat, double lon, const GeoBounds& b)
{
    const glm::dvec2 c = b.Center();
    // Aceleasi dimensiuni ca in ToHeightField: originea este centrul placii.
    const double x = (lon - b.west) * MetersPerDegreeLon(c.x) - 0.5 * (b.east - b.west) * MetersPerDegreeLon(c.x);
    const double z = (b.north - lat) * MetersPerDegreeLat() - 0.5 * (b.north - b.south) * MetersPerDegreeLat();
    return {static_cast<float>(x), static_cast<float>(z)};
}

glm::dvec2 LocalToGeo(float x, float z, const GeoBounds& b)
{
    const glm::dvec2 c = b.Center();
    const double lon = b.west + (x + 0.5 * (b.east - b.west) * MetersPerDegreeLon(c.x)) / MetersPerDegreeLon(c.x);
    const double lat = b.north - (z + 0.5 * (b.north - b.south) * MetersPerDegreeLat()) / MetersPerDegreeLat();
    return {lat, lon};
}

glm::vec3 LatLonToSphere(double lat, double lon, float radius)
{
    const double phi = glm::radians(lat);
    const double lambda = glm::radians(lon);
    return glm::vec3(static_cast<float>(std::cos(phi) * std::sin(lambda)), static_cast<float>(std::sin(phi)),
                     static_cast<float>(std::cos(phi) * std::cos(lambda))) *
           radius;
}

glm::dvec2 SphereToLatLon(const glm::vec3& p)
{
    const glm::vec3 n = glm::normalize(p);
    return {glm::degrees(std::asin(static_cast<double>(n.y))), glm::degrees(std::atan2(static_cast<double>(n.x), static_cast<double>(n.z)))};
}

} // namespace smmg::geo
