#pragma once

#include <glm/glm.hpp>

#include <map>
#include <string>
#include <vector>

namespace smmg::geo {

// Un obiect geografic dintr-un fisier GeoJSON (de exemplu Natural Earth sau un export OpenStreetMap).
//
// Coordonatele sunt (longitudine, latitudine) in grade, exact ca in GeoJSON.
//   - Point / MultiPoint:            fiecare punct este o parte cu un singur element;
//   - LineString / MultiLineString:  fiecare linie este o parte;
//   - Polygon / MultiPolygon:        fiecare inel este o parte (primul inel al unui poligon = conturul exterior,
//                                    urmatoarele = goluri); 'polygonStart' spune unde incepe fiecare poligon.
struct GeoFeature {
    enum class Type { Point, Line, Polygon };

    Type type = Type::Point;
    std::vector<std::vector<glm::dvec2>> parts;
    std::vector<int> polygonStart;                 // indicii din 'parts' unde incepe fiecare poligon
    std::map<std::string, std::string> properties; // valorile sunt pastrate ca text

    std::string Property(const std::string& key, const std::string& fallback = {}) const;
    double NumberProperty(const std::string& key, double fallback = 0.0) const;
};

// Citeste un FeatureCollection. Intoarce un vector gol (si scrie in log) daca fisierul lipseste sau e invalid.
std::vector<GeoFeature> LoadGeoJson(const std::string& path);

} // namespace smmg::geo
