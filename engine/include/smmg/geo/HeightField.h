#pragma once

#include <glm/glm.hpp>

#include <vector>

namespace smmg::gl {
struct Image;
}

namespace smmg::geo {

// O grila regulata de inaltimi (in metri), centrata in originea lumii.
//
//   - coloanele merg pe axa X (de la vest la est), randurile pe axa Z (de la nord la sud);
//   - esantionul (0, 0) este coltul nord-vest, la (-Width()/2, -Depth()/2);
//   - distanta dintre doua esantioane vecine este cellSize, pe ambele axe.
//
// Folosita pentru terenuri: din SRTM (smmg::geo::ToHeightField), dintr-o imagine sau generata procedural.
struct HeightField {
    int columns = 0;
    int rows = 0;
    float cellSize = 1.0f;
    std::vector<float> heights; // columns * rows valori, rand dupa rand

    bool Empty() const { return heights.empty(); }
    float Width() const { return (columns - 1) * cellSize; }
    float Depth() const { return (rows - 1) * cellSize; }

    // Inaltimea esantionului (coloana, rand); indicii din afara grilei sunt adusi la margine.
    float At(int column, int row) const;
    float& Ref(int column, int row) { return heights[static_cast<std::size_t>(row) * columns + column]; }

    // Pozitia in lume (x, z) a esantionului (coloana, rand).
    glm::vec2 SamplePosition(int column, int row) const;
    bool Contains(float x, float z) const;

    // Inaltimea terenului in punctul (x, z) din lume, prin interpolare biliniara intre cele 4 esantioane vecine.
    float HeightAt(float x, float z) const;
    // Normala suprafetei in (x, z), din diferente centrale.
    glm::vec3 NormalAt(float x, float z) const;

    // Intersectia unei raze cu terenul: pasi de 'step' metri, apoi injumatatirea intervalului.
    // Intoarce true si punctul de impact daca raza loveste terenul in cel mult maxDistance metri.
    bool Raycast(const glm::vec3& origin, const glm::vec3& direction, float maxDistance, glm::vec3& hit,
                 float step = 0.0f) const;

    float MinHeight() const;
    float MaxHeight() const;

    // O grila mai rara: pastreaza un esantion din 'step' pe fiecare axa.
    HeightField Downsampled(int step) const;

    // Din canalul 0 al unei imagini (0..1), inmultit cu heightScale.
    static HeightField FromImage(const gl::Image& image, float cellSize, float heightScale);
};

} // namespace smmg::geo
