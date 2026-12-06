# Proiect 13 – Relief Bran–Fundata din SRTM

Culoarul Rucăr–Bran, cu Branul, Fundata și Pasul Giuvala, și castelul pe poziția lui reală.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

## Cerințe minime

1. Zona Bran – Fundata – Rucăr colorată și texturată după altitudine și pantă, cu un shader propriu.
2. Coliziunea camerei cu terenul.
3. Castelul Bran simplificat (corpuri, turnuri, acoperișuri), pe poziția reală.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Drumul DN73 ca traseu pe teren
- Păduri instanțiate după pantă
- Zăpadă după altitudine
- Ceață în văi
- Hartă dinamică văzută de sus, cu poziția și orientarea camerei

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/bran_fundata.r16` (SRTM) și `bran_fundata_sat.jpg` (Sentinel-2). Castelul Bran: aproximativ 45.5149 N, 25.3672 E.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadSrtm`, `ToHeightField`, `GeoToLocal`
- `HeightField::HeightAt`, `NormalAt`: coliziunea, panta
- `Spline`, `geometry::Ribbon`: drumul
- `PerlinNoise`: variație în culori

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p13_bran_fundata.bat`, F5) sau din linia de comandă
(ținta `p13_bran_fundata`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
