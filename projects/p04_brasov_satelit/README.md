# Proiect 4 – Relief real Brașov cu textură satelitară

Brașovul, Tâmpa și Postăvaru din SRTM, cu imaginea satelitară Sentinel-2 drapată peste relief.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

## Cerințe minime

1. Terenul SRTM pentru Brașov, Tâmpa și Postăvaru (`geo/tampa_postavaru.r16`), cu iluminare.
2. Imaginea satelitară (`geo/tampa_postavaru_sat.jpg`) drapată pe teren, cu coordonatele de textură calculate din latitudine și longitudine. Tâmpa și Piața Sfatului trebuie să ajungă unde sunt în realitate.
3. Coliziunea camerei cu terenul, în mers pe jos și în zbor.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Etichete pentru punctele de interes
- Telecabina de pe Tâmpa animată pe cablu
- Zi și noapte
- LOD
- Ceață

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/tampa_postavaru.r16` (SRTM) și `tampa_postavaru_sat.jpg` (Copernicus Sentinel-2, 10 m/pixel). Google Earth nu se poate folosi: termenii lui nu permit extragerea imaginilor.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadSrtm`, `ToHeightField`, `GeoToLocal`, `LocalToGeo`
- `TextureOptions{.flipVertically = false}`: imaginea are nordul sus
- `HeightField::HeightAt`: coliziunea
- `hud::Label`: etichetele

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p04_brasov_satelit.bat`, F5) sau din linia de comandă
(ținta `p04_brasov_satelit`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
