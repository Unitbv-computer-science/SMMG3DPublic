# Proiect 8 – Oraș: București sau Brașov

O plimbare prin Piața Sfatului din Brașov (sau în jurul Palatului Parlamentului), ziua și noaptea.

**Nivel:** Mediu–mare. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Clădirea principală (Casa Sfatului sau Palatul Parlamentului) și încă o clădire reprezentativă (de exemplu Biserica Neagră).
2. Casele din jurul pieței, cu fațade texturate.
3. Cameră de pieton (la înălțimea ochilor) cu coliziune cu clădirile.
4. Zi și noapte, cu iluminat stradal.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Clădiri generate din contururile OpenStreetMap
- Mașini și pietoni pe trasee
- Umbre
- Reflexii în geamuri

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

OpenStreetMap (licența ODbL, cu mențiunea sursei în `CREDITS.md`) și fotografii proprii pentru fațade. Contururile OSM nu sunt în repository: le exportați voi (vezi `resources/geo/README.md`).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geometry::Box`, `Extrude`: clădirile (și contururile din GeoJSON)
- `geo::LoadGeoJson`: contururile OSM
- `AABB`, `PushOut`: coliziunea pietonului
- `Spline`: traseele pietonilor
- `fx::DayNightCycle`

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p08_oras.bat`, F5) sau din linia de comandă
(ținta `p08_oras`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
