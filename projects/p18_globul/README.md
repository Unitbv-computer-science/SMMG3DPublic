# Proiect 18 – Globul Pământului

Pământul văzut din spațiu, cu granițe, capitale, relief și Luna.

**Nivel:** Mediu. Face parte din **setul de bază** de 8 teme.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, nori pe glob, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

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

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p18_globul.bat`, F5) sau din linia de comandă
(ținta `p18_globul`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (simulare, control, coliziuni) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
