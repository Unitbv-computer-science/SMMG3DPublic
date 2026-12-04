#pragma once

#include <glm/glm.hpp>

#include <vector>

namespace smmg {

// O curba Catmull-Rom care trece prin toate punctele de control.
//
// Curba este parametrizata dupa lungime: PositionAt(s) da punctul aflat la s metri de la inceput, deci un
// obiect care avanseaza cu s += viteza * dt se misca uniform (tren, avion la rulare, adversari pe pista).
//
//   smmg::Spline track({{0, 0, 0}, {50, 0, 10}, {100, 5, 0}}, /*closed=*/false);
//   s = std::fmod(s + speed * dt, track.Length());
//   glm::mat4 model = track.FrameAt(s); // pozitie + orientare (Z local = directia de mers)
class Spline {
public:
    Spline() = default;
    explicit Spline(std::vector<glm::vec3> controlPoints, bool closed = false, int samplesPerSegment = 32);

    bool Empty() const { return points.size() < 2; }
    bool Closed() const { return closed; }
    float Length() const { return totalLength; }
    const std::vector<glm::vec3>& ControlPoints() const { return points; }

    // s este adus in [0, Length()] (sau luat modulo Length() pentru o curba inchisa).
    glm::vec3 PositionAt(float s) const;
    glm::vec3 TangentAt(float s) const; // vector unitar, directia de mers
    // Matrice de model: originea in PositionAt(s), axa Z locala pe tangenta, Y local cat mai aproape de 'up'.
    glm::mat4 FrameAt(float s, const glm::vec3& up = {0.0f, 1.0f, 0.0f}) const;

    // Puncte la distante egale de-a lungul curbei (pentru a construi sine, drumuri sau cabluri).
    std::vector<glm::vec3> Sample(float spacing) const;
    // Distanta s a punctului de pe curba cel mai apropiat de p (cautare pe esantioane).
    float ClosestDistance(const glm::vec3& p) const;

private:
    glm::vec3 Evaluate(int segment, float t) const;
    float ParameterAt(float s, int& segment) const;
    float Wrap(float s) const;

    std::vector<glm::vec3> points;
    bool closed = false;
    int samples = 32;
    std::vector<float> cumulative; // lungimea pana la fiecare esantion
    float totalLength = 0.0f;
};

} // namespace smmg
