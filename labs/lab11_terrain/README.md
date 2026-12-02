# Laborator 11 – Teren procedural

**Scop:** un teren generat cu zgomot Perlin, luminat și texturat după înălțime și pantă, pe care camera
poate merge, desenat eficient cu niveluri de detaliu (LOD) și eliminarea sectoarelor din afara
câmpului vizual (frustum culling).

**Curs asociat:** Săptămâna 11 – Generare procedurală și teren.

**Cod de bază:** fereastra, camera, cerul, texturile (`resources/textures/terrain`) și interfața ImGui
sunt gata. De completat: `starter/Terrain.cpp`, `starter/shaders/terrain.frag` și cerința 5 din
`starter/main.cpp`. Terenul are 512 × 512 celule de 1 m, împărțite în 8 × 8 sectoare de 64 × 64 celule.

## Cerințe (10 puncte)

1. **Grila (1 p).** În `BuildSectorMesh` construiți vârfurile (n + 1) × (n + 1) și indicii sectorului
   (două triunghiuri pe celulă). Coordonatele de textură sunt în metri.
2. **Heightmap din fBm (2 p).** În `Generate` calculați înălțimea fiecărui nod cu
   `smmg::PerlinNoise::Fbm`. Valorile se întind pe [0, 1], se ridică la puterea `exponent` și se înmulțesc
   cu `heightScale`. Sliderele din ImGui (seed, octave, persistență, lacunaritate) regenerează terenul.
3. **Normale și lumină (2 p).** Normala din diferențe centrale în `NormalAt` și o lumină direcțională
   (difuză + ambientală) în `terrain.frag`.
4. **Texturare după înălțime și pantă (2 p).** Iarbă pe zonele plane, stâncă pe pante (`N.y` mic), zăpadă
   peste o înălțime, amestecate lin cu `smoothstep`.
5. **Mers pe teren (1 p).** `GetElevation(x, z)` cu interpolare biliniară. Cu „Mers” bifat, camera stă la
   înălțimea ochilor deasupra terenului.
6. **Sectoare, LOD și frustum culling (2 p).**
   - fiecare sector are 3 meshe, cu pasul 1, 2 și 4 în heightmap;
   - LOD-ul se alege după distanța de la cameră la cutia sectorului;
   - „fuste” pe marginile sectoarelor acoperă crăpăturile dintre LOD-uri diferite;
   - sectoarele din afara frustum-ului nu se desenează. Planele se extrag din `projection * view`.

   ImGui afișează câte sectoare se desenează la fiecare LOD și numărul de triunghiuri. „Culori LOD” și
   „Wireframe” vă ajută să verificați.

## Bonus

- **Eroziune hidraulică** simplă (picături care sapă și depun material) aplicată heightmap-ului.
- **Vegetație:** copaci sau iarbă desenați cu `DrawInstanced`, doar pe pantele mici și sub zăpadă.
- **Triplanar mapping** pentru stâncă, ca textura să nu se mai întindă pe pantele abrupte.
- Heightmap încărcat dintr-o imagine (`smmg::gl::ReadImage`) în loc de zgomot.

## Indicații

- Nodul (i, j) are poziția `x = i · kCellSize − Size()/2`, `z = j · kCellSize − Size()/2`
  (folosiți `WorldPosition`).
- Normalele calculate cu `MeshData::ComputeNormals` ar avea discontinuități la marginile sectoarelor,
  de aceea le calculăm direct din heightmap.
- „Îngheață frustum” păstrează frustum-ul curent: mutați camera și vedeți ce sectoare au fost eliminate.
- Matricea glm este stocată pe coloane: `m[c][r]` este coloana c, rândul r.
