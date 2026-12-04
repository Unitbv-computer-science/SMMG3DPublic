# Proiect 9 – Aeroportul Otopeni

Aeroportul Henri Coandă, cu avioane care rulează spre pistă și decolează.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Piste și căi de rulare cu marcaje.
2. Turn de control, hangare, terminal.
3. Un avion care rulează pe un traseu (`Spline`).
4. Cameră liberă și cameră din turn.
5. Lumini de pistă noaptea.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Decolare pe traseu spline
- Vehicule de sol
- Umbre
- Ceață cu vizibilitate reglabilă
- Ecran radar

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/bucuresti.r16` (SRTM, include Otopeni); aeroportul e în jur de 44.571 N, 26.085 E, cu două piste paralele de 3500 m orientate 082° / 262°. Planul exact al pistelor se poate lua din OpenStreetMap (ODbL).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadSrtm`, `Crop`, `GeoToLocal`
- `Spline`: traseul de rulare și decolare
- `fx::BillboardBatch` cu `BlendMode::Additive`: luminile de pistă
- `hud::Label`: etichete

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p09_aeroport_otopeni.bat`, F5) sau din linia de comandă
(ținta `p09_aeroport_otopeni`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
