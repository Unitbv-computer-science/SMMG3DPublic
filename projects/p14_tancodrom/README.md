# Proiect 14 – Tancodrom

Un poligon cu tancuri care se deplasează pe teren accidentat și un elicopter care le survolează.

**Nivel:** Mare. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Teren (procedural sau un decupaj SRTM).
2. Cel puțin 3 tancuri cu turelă și țeavă articulate (graf de scenă), care se înclină după teren.
3. Elicopter cu rotor animat.
4. Zi și noapte, cu nori.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Proiectile și explozii
- Praf și urme pe teren
- Umbre
- Proiectoare noaptea
- Cameră din tanc, cu HUD

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modelele `resources/models/tank` și `resources/models/helicopter` (OBJ) sau modele proprii; teren SRTM sau procedural.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `PerlinNoise`, `geometry::Terrain`: terenul
- `HeightField::HeightAt`, `NormalAt`: așezarea tancului pe teren
- `Model` (Assimp): modelele OBJ
- `fx::ParticleSystem`: explozii, fum, praf
- `hud::HeadingTape`, `hud::Bar`

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p14_tancodrom.bat`, F5) sau din linia de comandă
(ținta `p14_tancodrom`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
