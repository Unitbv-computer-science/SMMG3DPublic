# Proiect 13 – Relief Bran–Fundata din SRTM

Culoarul Rucăr–Bran, cu Branul, Fundata și Pasul Giuvala, și castelul pe poziția lui reală.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Zona Bran – Fundata – Rucăr colorată și texturată după altitudine și pantă, cu un shader propriu.
2. Coliziunea camerei cu terenul.
3. Castelul Bran simplificat (corpuri, turnuri, acoperișuri), pe poziția reală.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Drumul DN73 ca traseu pe teren
- Păduri instanțiate după pantă
- Zăpadă după altitudine
- Ceață în văi

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/bran_fundata.r16` (SRTM) și `bran_fundata_sat.jpg` (Sentinel-2). Castelul Bran: aproximativ 45.5149 N, 25.3672 E.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadSrtm`, `ToHeightField`, `GeoToLocal`
- `HeightField::HeightAt`, `NormalAt`: coliziunea, panta
- `Spline`, `geometry::Ribbon`: drumul
- `PerlinNoise`: variație în culori

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p13_bran_fundata.bat`, F5) sau din linia de comandă
(ținta `p13_bran_fundata`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Terenul sau scena, camera și modelele provizorii |
| 2 | S8 | Texturi, iluminare, modelele finale, coliziuni |
| 3 | S11 | Umbre, cer zi–noapte, apă, nori sau post-procesare, după temă |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

| Criteriu | Din nota proiectului |
| --- | --- |
| Cerințele minime | 50% |
| Extensii (trei, câte una pentru fiecare membru) | 25% |
| Calitate: cel puțin 30 FPS în laborator, fără erori OpenGL, cod organizat pe engine | 10% |
| Prezentare și înțelegere: fiecare membru își explică partea și codul ales de profesor | 15% |

Regulile comune (echipe, fork, AI, licențe) sunt în [projects/README.md](../README.md).
