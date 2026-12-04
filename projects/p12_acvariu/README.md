# Proiect 12 – Acvariu

Un acvariu cu pești care înoată în banc printre plante și pietre.

**Nivel:** Mic–mediu. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Cutie de sticlă transparentă (desenată ultima, cu blending, fără scriere în depth buffer).
2. Apă cu ceață în interior.
3. Cel puțin 20 de pești desenați instanțiat, care înoată; corpul se unduiește în vertex shader.
4. Plante care se leagănă și pietre.
5. Bule.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Banc de pești (boids)
- Caustici pe fund
- Refracție prin sticlă
- Peștii ocolesc pereții
- Hrănire interactivă

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modele libere sau procedurale.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `Mesh::DrawInstanced`: peștii
- `geometry::Ribbon`, `Sphere`: plante și pietre
- `fx::ParticleSystem`: bulele

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p12_acvariu.bat`, F5) sau din linia de comandă
(ținta `p12_acvariu`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
