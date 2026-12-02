#include "Terrain.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr int kSamples = Terrain::kCells + 1;
constexpr float kSkirtDepth = 4.0f;

} // namespace

// ---------------------------------------------------------------- Frustum (cerinta 6)

// TODO (cerinta 6): extrageti cele 6 plane din matricea m = projection * view (Gribb-Hartmann).
// Cu r0..r3 randurile matricei, planele sunt r3 + r0, r3 - r0 (stanga, dreapta), r3 + r1, r3 - r1
// (jos, sus), r3 + r2, r3 - r2 (aproape, departe). Normalizati fiecare plan (impartiti la |normala|).
// Atentie: glm stocheaza matricea pe coloane, deci randul r este (m[0][r], m[1][r], m[2][r], m[3][r]).
Frustum Frustum::FromMatrix(const glm::mat4& m)
{
    (void)m;
    return {};
}

// TODO (cerinta 6): cutia este in afara daca, pentru un plan, chiar si varful ei cel mai departat
// in directia normalei ("p-vertex") are dot(normala, p) + d < 0.
bool Frustum::Intersects(const glm::vec3& boxMin, const glm::vec3& boxMax) const
{
    (void)boxMin;
    (void)boxMax;
    return true;
}

// ---------------------------------------------------------------- Terrain

void Terrain::Generate(const TerrainSettings& s)
{
    // TODO (cerinta 2): pentru fiecare nod (i, j), inaltimea vine din zgomotul fBm:
    //   const smmg::PerlinNoise noise(s.seed);
    //   noise.Fbm(x * s.frequency, z * s.frequency, s.octaves, s.persistence, s.lacunarity)
    // unde (x, z) este pozitia nodului in lume (WorldPosition). Valorile fBm sunt aproape de 0.5:
    // intindeti-le pe [0, 1] (minim si maxim), ridicati-le la puterea s.exponent si inmultiti cu
    // s.heightScale.
    (void)s;
    heights.assign(static_cast<std::size_t>(kSamples) * kSamples, 0.0f);
    minHeight = 0.0f;
    maxHeight = s.heightScale;

    sectors.clear();
    sectors.resize(kSectorsPerSide * kSectorsPerSide);
    for (int sz = 0; sz < kSectorsPerSide; ++sz) {
        for (int sx = 0; sx < kSectorsPerSide; ++sx) {
            Sector& sector = sectors[sz * kSectorsPerSide + sx];
            // TODO (cerinta 6): nivelul de detaliu 'lod' foloseste pasul 1 << lod (1, 2, 4).
            for (int lod = 0; lod < kLodCount; ++lod) {
                sector.lods[lod] = smmg::Mesh(BuildSectorMesh(sx, sz, 1));
            }
            // TODO (cerinta 6): cutia sectorului trebuie sa cuprinda inaltimea minima si maxima a
            // nodurilor din sector (si fusta, kSkirtDepth mai jos).
            const glm::vec3 a = WorldPosition(sx * kSectorCells, sz * kSectorCells);
            const glm::vec3 b = WorldPosition((sx + 1) * kSectorCells, (sz + 1) * kSectorCells);
            sector.boundsMin = {a.x, 0.0f, a.z};
            sector.boundsMax = {b.x, 0.0f, b.z};
        }
    }
}

float Terrain::HeightAt(int i, int j) const
{
    i = std::clamp(i, 0, kCells);
    j = std::clamp(j, 0, kCells);
    return heights[static_cast<std::size_t>(j) * kSamples + i];
}

glm::vec3 Terrain::WorldPosition(int i, int j) const
{
    const float half = Size() * 0.5f;
    return {i * kCellSize - half, heights.empty() ? 0.0f : HeightAt(i, j), j * kCellSize - half};
}

// TODO (cerinta 3): normala din diferente centrale:
//   dh/dx = H(i + 1, j) - H(i - 1, j),  dh/dz = H(i, j + 1) - H(i, j - 1)
//   N = normalize(-dh/dx, 2 * kCellSize, -dh/dz)
glm::vec3 Terrain::NormalAt(int i, int j) const
{
    (void)i;
    (void)j;
    return {0.0f, 1.0f, 0.0f};
}

smmg::MeshData Terrain::BuildSectorMesh(int sectorX, int sectorZ, int step) const
{
    smmg::MeshData data;
    const int n = kSectorCells / step; // celule pe latura la acest LOD
    const int i0 = sectorX * kSectorCells;
    const int j0 = sectorZ * kSectorCells;

    // TODO (cerinta 1): grila sectorului.
    //  - (n + 1) x (n + 1) varfuri; varful (c, r) corespunde nodului (i0 + c * step, j0 + r * step):
    //      v.position = WorldPosition(i, j), v.normal = NormalAt(i, j),
    //      v.texCoords = (i, j) * kCellSize (in metri; repetarea o face shaderul)
    //  - doua triunghiuri pe celula: a, b, a + 1 si a + 1, b, b + 1 (a = r * (n + 1) + c, b = a + n + 1)
    (void)n;
    (void)i0;
    (void)j0;

    // TODO (cerinta 6): "fuste" pe cele 4 margini - copiati varfurile marginii cu y mai mic cu
    // kSkirtDepth si uniti-le cu marginea prin triunghiuri. Ele acopera crapaturile dintre sectoare
    // vecine cu LOD diferit.
    return data;
}

// TODO (cerinta 5): inaltimea in punctul (x, z) prin interpolare biliniara intre cele 4 noduri ale
// celulei care contine punctul. Nodul (i, j) are x = i * kCellSize - Size() / 2 (la fel pentru z).
float Terrain::GetElevation(float x, float z) const
{
    (void)x;
    (void)z;
    return 0.0f;
}

TerrainStats Terrain::Draw(const smmg::gl::Shader& shader, const glm::vec3& cameraPos, const Frustum& frustum,
                           bool frustumCulling, const std::array<float, kLodCount - 1>& lodDistances) const
{
    TerrainStats stats;
    for (const Sector& sector : sectors) {
        if (frustumCulling && !frustum.Intersects(sector.boundsMin, sector.boundsMax)) {
            ++stats.sectorsCulled;
            continue;
        }
        // TODO (cerinta 6): alegeti LOD-ul dupa distanta de la camera la cutia sectorului:
        // LOD 0 pana la lodDistances[0], LOD 1 pana la lodDistances[1], apoi LOD 2.
        (void)cameraPos;
        (void)lodDistances;
        const int lod = 0;
        shader.Set("uLod", lod);
        sector.lods[lod].Draw();
        ++stats.sectorsDrawn;
        ++stats.sectorsPerLod[lod];
        stats.triangles += sector.lods[lod].IndexCount() / 3;
    }
    return stats;
}
