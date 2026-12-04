# Laborator 11 – Teren procedural

**Scop:** un teren generat cu zgomot Perlin, luminat și texturat după înălțime și pantă, pe care camera
poate merge, desenat eficient cu niveluri de detaliu (LOD) și eliminarea sectoarelor din afara
câmpului vizual (frustum culling).

**Curs asociat:** Săptămâna 11 – Generare procedurală și teren.

**Cod de bază:** fereastra, camera, cerul, texturile (`resources/textures/terrain`) și interfața ImGui
sunt gata. De completat: `starter/Terrain.cpp`, `starter/shaders/terrain.frag` și cerința 5 din
`starter/main.cpp`. Terenul are 512 × 512 celule de 1 m, împărțite în 8 × 8 sectoare de 64 × 64 celule.

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab11_terrain.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab11_terrain/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Harta de înălțimi.** Terenul este o grilă regulată în planul XZ; fiecare vârf are o singură înălțime
y = h(x, z). Înălțimile pot veni dintr-o imagine în tonuri de gri sau dintr-o funcție procedurală.

**Zgomot Perlin și fBm.** Zgomotul Perlin dă valori pseudo-aleatoare care variază lin. Un relief natural
se obține adunând mai multe **octave** de zgomot (*fractional Brownian motion*): fiecare octavă are
frecvența de *lacunaritate* ori mai mare (de obicei 2) și amplitudinea de *persistență* ori mai mică (de
obicei 0,5). Același *seed* dă mereu același teren. Normalizând înălțimile în [0, 1] și ridicându-le la
o putere mai mare ca 1 obținem văi largi și vârfuri ascuțite.

**Normale prin diferențe centrale.** Panta pe X și pe Z se află din înălțimile vecinilor stânga-dreapta,
respectiv față-spate. Normala este perpendiculară pe aceste pante, deci netedă și identică pe marginea
dintre două bucăți de teren.

**Texturare după altitudine și pantă.** Fragment shader-ul amestecă trei texturi: iarbă jos, stâncă unde
panta e mare (componenta Y a normalei e mică) și zăpadă sus, dar nu pe pereți verticali. Ceața spre
orizont ascunde capătul terenului.

**Mersul pe teren.** Altitudinea într-un punct oarecare se află prin **interpolare biliniară** între
cele patru vârfuri ale celulei în care cade punctul.

**Nivel de detaliu (LOD).** Terenul se împarte în sectoare. Sectoarele apropiate se desenează cu toate
vârfurile, cele îndepărtate cu pas 2 sau 4. Între sectoare cu niveluri diferite apar fisuri, acoperite cu
„fuste” verticale pe margini. **Frustum culling**: sectoarele a căror cutie se află în întregime în afara
celor 6 planuri ale frustumului camerei nu se desenează deloc.

## Rezultatul așteptat

![Laborator 11 – Teren procedural – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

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

## Resurse

- [Inigo Quilez – fBm](https://iquilezles.org/articles/fbm/)
- [Red Blob Games – terrain from noise](https://www.redblobgames.com/maps/terrain-from-noise/)
- [Gribb & Hartmann – extragerea planurilor frustumului (PDF)](https://www.gamedevs.org/uploads/fast-extraction-viewing-frustum-planes-from-world-view-projection-matrix.pdf)
- [Exemplu: OpenGL Procedural Terrain](https://github.com/teodorplop/OpenGL-Procedural-Terrain)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
