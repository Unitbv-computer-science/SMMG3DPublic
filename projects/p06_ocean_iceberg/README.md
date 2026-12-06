# Proiect 6 – Ocean, Titanic și iceberg

Un pachebot traversează oceanul noaptea și se apropie de un aisberg.

**Nivel:** Mediu–mare. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

## Cerințe minime

1. Ocean cu valuri, reflexie și Fresnel.
2. Nava (corp, punți, 4 coșuri, catarge), care înaintează și se leagănă pe valuri.
3. Aisbergul, cu partea de sub apă vizibilă. Camera poate fi deasupra și sub apă.
4. Noapte cu stele și luminile navei (hublouri, felinare).

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Fum din coșuri
- Înclinarea și scufundarea navei, animate
- Ceață
- Spumă pe creste
- Bărci de salvare

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Model de navă propriu sau liber; aisbergul poate fi procedural (sferă deformată cu zgomot).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geometry::Grid`, `Extrude`: oceanul și corpul navei
- `PerlinNoise`: aisbergul
- `fx::DayNightCycle` (`dayOfYear`), `SkyRenderer`: cerul cu stele și luna
- `fx::ParticleSystem`: fumul
- `fx::BillboardBatch` (`BlendMode::Additive`): hublourile

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p06_ocean_iceberg.bat`, F5) sau din linia de comandă
(ținta `p06_ocean_iceberg`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
