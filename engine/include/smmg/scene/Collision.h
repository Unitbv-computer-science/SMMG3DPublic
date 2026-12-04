#pragma once

#include <glm/glm.hpp>

namespace smmg {

class Camera;

// Forme si teste simple de coliziune, pentru camere, vehicule si selectarea obiectelor cu mouse-ul.

struct Ray {
    glm::vec3 origin{0.0f};
    glm::vec3 direction{0.0f, 0.0f, -1.0f}; // unitar
};

struct AABB {
    glm::vec3 min{0.0f};
    glm::vec3 max{0.0f};

    static AABB FromCenter(const glm::vec3& center, const glm::vec3& halfSize) { return {center - halfSize, center + halfSize}; }
    glm::vec3 Center() const { return 0.5f * (min + max); }
    glm::vec3 HalfSize() const { return 0.5f * (max - min); }
    bool Contains(const glm::vec3& p) const;
    bool Overlaps(const AABB& other) const;
    // Cutia care cuprinde aceasta cutie transformata cu matricea m (de exemplu dupa o rotatie).
    AABB Transformed(const glm::mat4& m) const;
};

struct Sphere {
    glm::vec3 center{0.0f};
    float radius = 1.0f;
};

// Distanta t >= 0 de-a lungul razei pana la primul punct de intersectie.
bool Intersect(const Ray& ray, const AABB& box, float& t);
bool Intersect(const Ray& ray, const Sphere& sphere, float& t);
// Planul cu normala n care trece prin punctul p.
bool IntersectPlane(const Ray& ray, const glm::vec3& p, const glm::vec3& n, float& t);

bool Overlaps(const Sphere& sphere, const AABB& box);
// Cat trebuie mutata sfera ca sa nu mai intre in cutie (vector nul daca nu se ating).
// Folosit pentru a opri camera sau un vehicul la peretii cladirilor.
glm::vec3 PushOut(const Sphere& sphere, const AABB& box);

// Raza care pleaca din camera prin pixelul (x, y) al ferestrei, cu originea in coltul stanga-sus.
Ray ScreenRay(const Camera& camera, float aspectRatio, glm::vec2 pixel, glm::vec2 viewportSize);

} // namespace smmg
