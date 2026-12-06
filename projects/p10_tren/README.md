# Proiect 10 – Trenul București–Brașov

Un tren pe Valea Prahovei, între Predeal și Brașov, pe relieful real.

**Nivel:** Mare. Face parte din **setul de bază** de 8 teme.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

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

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p10_tren.bat`, F5) sau din linia de comandă
(ținta `p10_tren`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
