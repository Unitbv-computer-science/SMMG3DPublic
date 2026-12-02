#pragma once

#include <smmg/smmg.h>

#include <array>
#include <cstdint>
#include <vector>

// Parametrii zgomotului folosit pentru relief.
struct TerrainSettings {
    std::uint32_t seed = 2027;
    int octaves = 6;
    float persistence = 0.5f;
    float lacunarity = 2.0f;
    float frequency = 1.0f / 160.0f; // cate "dealuri" pe unitate de lume
    float heightScale = 80.0f;       // inaltimea maxima
    float exponent = 2.0f;           // > 1 aplatizeaza vaile si ascute varfurile
};

// Un plan al volumului de vizualizare: dot(normal, p) + d >= 0 pentru punctele din interior.
struct Plane {
    glm::vec3 normal{0.0f, 1.0f, 0.0f};
    float d = 0.0f;
};

// Volumul de vizualizare (frustum) extras din matricea projection * view (metoda Gribb-Hartmann).
struct Frustum {
    std::array<Plane, 6> planes{};

    static Frustum FromMatrix(const glm::mat4& viewProjection);
    // false daca cutia aliniata cu axele este complet in afara unuia dintre plane.
    bool Intersects(const glm::vec3& boxMin, const glm::vec3& boxMax) const;
};

struct TerrainStats {
    int sectorsDrawn = 0;
    int sectorsCulled = 0;
    std::array<int, 3> sectorsPerLod{};
    std::size_t triangles = 0;
};

// Teren impartit in sectoare de kSectorCells x kSectorCells celule. Fiecare sector are 3 niveluri
// de detaliu (LOD): pasul 1, 2 si 4 in heightmap.
class Terrain {
public:
    static constexpr int kSectorsPerSide = 8;
    static constexpr int kSectorCells = 64;
    static constexpr int kCells = kSectorsPerSide * kSectorCells; // 512 celule pe latura
    static constexpr float kCellSize = 1.0f;                       // metri pe celula
    static constexpr int kLodCount = 3;

    void Generate(const TerrainSettings& settings);

    // Inaltimea terenului intr-un punct oarecare (x, z), prin interpolare biliniara.
    float GetElevation(float x, float z) const;

    TerrainStats Draw(const smmg::gl::Shader& shader, const glm::vec3& cameraPos, const Frustum& frustum,
                      bool frustumCulling, const std::array<float, kLodCount - 1>& lodDistances) const;

    float Size() const { return kCells * kCellSize; }
    float MinHeight() const { return minHeight; }
    float MaxHeight() const { return maxHeight; }

private:
    struct Sector {
        std::array<smmg::Mesh, kLodCount> lods;
        glm::vec3 boundsMin{0.0f};
        glm::vec3 boundsMax{0.0f};
    };

    // Inaltimea in nodul (i, j) al heightmap-ului; i = coloana (X), j = randul (Z).
    float HeightAt(int i, int j) const;
    glm::vec3 NormalAt(int i, int j) const;
    glm::vec3 WorldPosition(int i, int j) const;
    smmg::MeshData BuildSectorMesh(int sectorX, int sectorZ, int step) const;

    std::vector<float> heights; // (kCells + 1)^2 valori
    std::vector<Sector> sectors;
    float minHeight = 0.0f;
    float maxHeight = 0.0f;
};
