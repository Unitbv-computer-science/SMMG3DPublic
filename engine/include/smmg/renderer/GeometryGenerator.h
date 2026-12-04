#pragma once

#include "smmg/renderer/Mesh.h"

#include <glm/glm.hpp>

#include <vector>

namespace smmg::geo {
struct HeightField;
}

namespace smmg::geometry {

// Toate functiile intorc MeshData (pe CPU). Pentru desenare: Mesh mesh(geometry::Box());

// Cutie centrata in origine, cu normale si coordonate de textura pe fiecare fata (24 de varfuri).
MeshData Box(float width = 1.0f, float height = 1.0f, float depth = 1.0f);

// Sfera UV centrata in origine.
MeshData Sphere(float radius = 0.5f, unsigned int slices = 32, unsigned int stacks = 16);

// Grila in planul XZ, centrata in origine, cu m x n celule. Baza pentru teren si apa.
MeshData Grid(float width, float depth, unsigned int columns, unsigned int rows);

// Patrat in planul XY de la (-1,-1) la (1,1): pentru post-procesare si billboard-uri.
MeshData Quad();

// Cub de 36 de varfuri doar cu pozitii, pentru skybox (fetele spre interior).
MeshData SkyboxCube();


// ---------------------------------------------------------------------------------------------
// Forme pentru modele construite din piese (vehicule, cladiri, decoruri) si pentru terenuri.
// Toate au normale, coordonate de textura si tangente.
// ---------------------------------------------------------------------------------------------

// Cilindru vertical centrat in origine, cu capace (inaltimea pe axa Y).
MeshData Cylinder(float radius = 0.5f, float height = 1.0f, unsigned int slices = 32, bool caps = true);

// Con cu baza la y = -height/2 si varful la y = +height/2.
MeshData Cone(float radius = 0.5f, float height = 1.0f, unsigned int slices = 32);

// Tor in planul XZ: R = raza cercului mare, r = raza tubului.
MeshData Torus(float R = 0.5f, float r = 0.15f, unsigned int slices = 48, unsigned int sides = 16);

// Disc in planul XZ, cu normala +Y.
MeshData Disk(float radius = 0.5f, unsigned int slices = 32);

// Corp de rotatie: profilul (raza, y) este rotit in jurul axei Y. Primul si ultimul punct pot avea raza 0
// (varfuri). Bun pentru fuselaje, carene, cosuri, coloane, sticle.
MeshData Lathe(const std::vector<glm::vec2>& profile, unsigned int slices = 32);

// Tub de raza data de-a lungul unei linii de puncte (cabluri, sine, conducte, drumuri rotunjite).
MeshData Tube(const std::vector<glm::vec3>& path, float radius, unsigned int sides = 12,
              const glm::vec3& up = {0.0f, 1.0f, 0.0f});

// Banda plata de latime data de-a lungul unei linii de puncte (drumuri, piste, traverse de cale ferata).
// v creste de-a lungul benzii cu 1 la fiecare 'uvLength' metri.
MeshData Ribbon(const std::vector<glm::vec3>& path, float width, float uvLength = 1.0f,
                const glm::vec3& up = {0.0f, 1.0f, 0.0f});

// Prisma: un poligon simplu din planul XZ (puncte (x, z), in orice sens) ridicat de la y = 0 la y = height.
// Pentru cladiri dupa contur, ziduri, platforme. Acoperisul este triangulat prin "ear clipping".
MeshData Extrude(const std::vector<glm::vec2>& polygon, float height, bool top = true, bool bottom = false);

// Plasa unui teren: un varf pentru fiecare esantion al grilei (cu 'step' > 1 se sare peste esantioane).
// Coordonatele de textura: (0, 0) in coltul nord-vest, (1, 1) in coltul sud-est.
MeshData Terrain(const geo::HeightField& field, int step = 1);

} // namespace smmg::geometry
