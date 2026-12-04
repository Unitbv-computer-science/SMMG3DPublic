# Proiect 18 – Globul Pământului

Pământul văzut din spațiu, cu granițe, capitale, relief și Luna.

**Nivel:** Mediu. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Sferă cu textura apelor și a continentelor, cu coordonate de textură din latitudine și longitudine.
2. Granițele țărilor.
3. Numele capitalelor ca etichete, doar pe fața vizibilă a globului.
4. Relief prin normal map.
5. Pământul se rotește în jurul axei înclinate, iar Luna orbitează.
6. Cer cu stele.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Luminile orașelor pe partea de noapte
- Atmosferă (Fresnel)
- Nori care se rotesc separat
- Click pe o capitală
- Zoom cu LOD

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/earth_color.jpg`, `earth_normal.png`, `earth_height.png`, `capitals.geojson`, `borders.geojson`, `countries.geojson` (Natural Earth și dalele de elevație AWS, domeniu public). Se pot folosi și NASA Blue Marble / Black Marble.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadGeoJson`, `geo::LatLonToSphere`: granițele și capitalele
- `Mesh(data, GL_LINES)`: granițele ca linii
- `hud::Label`: numele capitalelor
- `ScreenRay`, `Intersect(Ray, Sphere)`: click pe glob
- `fx::SkyRenderer`: stelele

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p18_globul.bat`, F5) sau din linia de comandă
(ținta `p18_globul`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
