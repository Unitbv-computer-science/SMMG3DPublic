# Proiect 10 – Trenul București–Brașov

Un tren pe Valea Prahovei, între Predeal și Brașov, pe relieful real.

**Nivel:** Mare. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Calea ferată pe un traseu spline peste teren (de exemplu Predeal – Brașov): șine, traverse, terasament, cu panta netezită.
2. Locomotiva și vagoanele, care urmăresc traseul.
3. Cameră în cabină, în vagon și din exterior.
4. Panoul mecanicului: manetă de tracțiune, frână, vitezometru.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Tuneluri
- Gări (Sinaia, Predeal)
- Farul locomotivei noaptea
- Ploaie sau zăpadă
- Semnale feroviare

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/brasov.r16` (SRTM) și `rail_predeal_brasov.geojson` (traseul, din Natural Earth, plus 4 stații). Traseul are precizie de ordinul sutelor de metri: trebuie curățat și netezit.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadGeoJson`, `GeoToLocal`: traseul
- `Spline` (`PositionAt`, `TangentAt`, `FrameAt`, `Sample`)
- `geometry::Tube`, `Ribbon`: șinele și terasamentul
- `hud::Gauge`, `hud::Bar`: panoul
- `fx::ParticleSystem`: zăpada

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p10_tren.bat`, F5) sau din linia de comandă
(ținta `p10_tren`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
