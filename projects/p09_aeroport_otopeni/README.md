# Proiect 9 – Aeroportul Otopeni

Aeroportul Henri Coandă, cu avioane care rulează spre pistă și decolează.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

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

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p09_aeroport_otopeni.bat`, F5) sau din linia de comandă
(ținta `p09_aeroport_otopeni`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
