# Proiect 2 – Relief SRTM colorat după altitudine

Harta în relief a unei zone reale, colorată ca o hartă fizică: albastru jos, apoi verde, galben, maro și alb pe vârfuri.

**Nivel:** Mic–mediu. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Încărcarea unui fișier SRTM: un `.hgt` întreg (de exemplu `N45E025.hgt`) și decupajele din `resources/geo`. Mesh cu normale și iluminare.
2. Gradient albastru – verde – galben – maro – alb după altitudine, calculat în fragment shader.
3. Pragurile și culorile gradientului reglabile din ImGui.
4. Cameră de mers (la înălțimea ochilor) și de zbor, care nu coboară niciodată sub teren.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Curbe de nivel în shader
- Minimap 2D
- LOD
- Lac sau mare la cota 0
- Mai multe tile-uri SRTM lipite

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Orice decupaj din `resources/geo` sau orice tile SRTM de 1° × 1° descărcat (vezi `resources/geo/README.md`).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadSrtm` (citește `.hgt` și `.r16`), `geo::ToHeightField`
- `geometry::Terrain`: mesh-ul cu normale
- `HeightField::HeightAt`, `MinHeight`, `MaxHeight`
- `fx::SceneShader`: un punct de plecare pentru propriul shader

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p02_relief_srtm.bat`, F5) sau din linia de comandă
(ținta `p02_relief_srtm`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
