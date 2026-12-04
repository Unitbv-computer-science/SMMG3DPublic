# Proiect 15 – Oraș în stil Barbie Land (inspirat)

Un oraș de jucărie în culori pastel, străbătut cu o mașină decapotabilă.

**Nivel:** Mic–mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Oraș stilizat în culori pastel: case, străzi, piscină, plajă, palmieri.
2. O mașină decapotabilă din piese, cu roți care se rotesc și roțile din față care virează.
3. Mașina este condusă de jucător (W/S, A/D), cu o cameră care o urmărește.
4. Cer senin, cu ciclu zi–noapte.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Toon shading cu contur
- Umbre
- Roată mare (de bâlci) animată
- Apus
- Instanțiere de clădiri
- Capotă care se ridică și se coboară

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modele proprii sau kit-uri CC0 (de exemplu Kenney). Nu se folosesc logo-uri sau modele extrase din jocuri și filme.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `Spline`, `geometry::Ribbon`: străzile
- `geometry::Box`, `Extrude`, `Tube`, `Cone`: casele și palmierii
- `AABB`, `PushOut`: coliziuni
- `hud::Gauge`: vitezometrul

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p15_oras_pastel.bat`, F5) sau din linia de comandă
(ținta `p15_oras_pastel`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
