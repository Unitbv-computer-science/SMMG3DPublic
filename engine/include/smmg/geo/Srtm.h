#pragma once

#include "smmg/geo/HeightField.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <string>
#include <vector>

namespace smmg::geo {

// Un dreptunghi in coordonate geografice (grade zecimale, latitudine N si longitudine E pozitive).
struct GeoBounds {
    double south = 0.0;
    double west = 0.0;
    double north = 0.0;
    double east = 0.0;

    glm::dvec2 Center() const { return {0.5 * (south + north), 0.5 * (west + east)}; } // (lat, lon)
    bool Contains(double lat, double lon) const { return lat >= south && lat <= north && lon >= west && lon <= east; }
};

// Date de elevatie SRTM: esantioane int16 in metri, randul 0 = marginea de nord.
//
// Doua formate:
//   - .hgt original (NASA): un patrat de 1 x 1 grade, 3601 x 3601 (1") sau 1201 x 1201 (3") valori
//     big-endian; numele fisierului da coltul de sud-vest, de exemplu N45E025.hgt;
//   - decupaj al cursului: <nume>.r16 (valori int16 little-endian) + <nume>.txt cu dimensiunile si limitele,
//     generat cu tools/srtm_crop.py (vezi resources/geo/README.md).
struct SrtmTile {
    GeoBounds bounds;
    int columns = 0;
    int rows = 0;
    std::vector<std::int16_t> samples;

    bool Empty() const { return samples.empty(); }
    std::int16_t At(int column, int row) const;
    // Elevatia (m) in punctul geografic dat, interpolata biliniar.
    float ElevationAt(double lat, double lon) const;
};

// Valoarea folosita de SRTM pentru "lipsa date" (de exemplu apa sau umbra radar).
constexpr std::int16_t kSrtmVoid = -32768;

// Incarca un fisier .hgt sau .r16 (dupa extensie). Golurile sunt completate din vecini.
// Intoarce o placa goala (Empty()) si scrie in log daca fisierul nu poate fi citit.
SrtmTile LoadSrtm(const std::string& path);

// Partea din placa aflata in limitele date.
SrtmTile Crop(const SrtmTile& tile, const GeoBounds& bounds);

// Transforma placa intr-un teren in metri, centrat in origine, cu nord spre -Z si est spre +X.
// Esantioanele sunt reinterpolate astfel incat distanta dintre ele sa fie aceeasi pe ambele axe
// (un grad de longitudine are mai putini metri decat unul de latitudine). 'step' rareste grila.
HeightField ToHeightField(const SrtmTile& tile, int step = 1);

// Conversii intre coordonate geografice si coordonatele lumii terenului (x spre est, z spre sud, metri),
// pentru terenul obtinut cu ToHeightField din placa cu limitele 'bounds'.
glm::vec2 GeoToLocal(double lat, double lon, const GeoBounds& bounds);
glm::dvec2 LocalToGeo(float x, float z, const GeoBounds& bounds); // (lat, lon)

// Metri pe grad la latitudinea data (aproximatia sferica, suficienta pentru zone de cativa zeci de km).
double MetersPerDegreeLat();
double MetersPerDegreeLon(double latitude);

// Un punct de pe o sfera de raza 'radius' (globul): latitudinea si longitudinea in grade.
// Polul nord este +Y, meridianul 0 trece prin +Z, longitudinile estice spre +X.
glm::vec3 LatLonToSphere(double lat, double lon, float radius);
glm::dvec2 SphereToLatLon(const glm::vec3& p); // (lat, lon)

} // namespace smmg::geo
