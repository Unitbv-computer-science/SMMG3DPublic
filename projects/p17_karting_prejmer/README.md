# Proiect 17 – Karting la Prejmer

Curse de karting pe pista de lângă Prejmer, cu adversari și cronometru.

**Nivel:** Mediu–mare. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Traseul pistei (`Spline` închis) și mesh-ul ei, după imaginea satelitară sau OpenStreetMap, așezate pe teren.
2. Kart-ul din piese, cu roți care se rotesc și roțile din față care virează.
3. Fizică simplificată: accelerare, frânare, viraj, frecare.
4. Cameră în kart (cu volan) și cameră din exterior.
5. Bord: viteză, tur, cronometru.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Adversari care urmăresc traseul
- Coliziune cu parapetele
- Urme de frânare
- Noapte cu proiectoare
- Reluarea turului

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/brasov.r16` (SRTM) și `brasov_sat.jpg` (Sentinel-2) pentru zona Prejmer; traseul pistei se desenează după imagine sau se ia din OpenStreetMap (ODbL).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `Spline` (`ClosestDistance`, `FrameAt`): pista, turul, adversarii
- `geometry::Ribbon`, `Tube`: asfaltul și parapetele
- `geo::Crop`, `GeoToLocal`
- `hud::Gauge`, `hud::Label`

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p17_karting_prejmer.bat`, F5) sau din linia de comandă
(ținta `p17_karting_prejmer`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
