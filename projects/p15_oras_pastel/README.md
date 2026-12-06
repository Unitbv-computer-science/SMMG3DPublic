# Proiect 15 – Oraș în stil Barbie Land (inspirat)

Un oraș de jucărie în culori pastel, străbătut cu o mașină decapotabilă.

**Nivel:** Mic–mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

## Cerințe minime

1. Oraș stilizat în culori pastel: case, străzi, piscină, plajă, palmieri.
2. O mașină decapotabilă din piese, cu roți care se rotesc și roțile din față care virează.
3. Mașina este condusă de jucător (W/S, A/D), cu o cameră care o urmărește.
4. Cer senin, cu ciclu zi–noapte.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Toon shading cu contur
- Roată mare (de bâlci) animată
- Apus
- Instanțiere de clădiri
- Capotă care se ridică și se coboară
- Intersecții cu semafoare și mașini autonome pe trasee

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modele proprii sau kit-uri CC0 (de exemplu Kenney). Nu se folosesc logo-uri sau modele extrase din jocuri și filme.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `Spline`, `geometry::Ribbon`: străzile
- `geometry::Box`, `Extrude`, `Tube`, `Cone`: casele și palmierii
- `AABB`, `PushOut`: coliziuni
- `hud::Gauge`: vitezometrul

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p15_oras_pastel.bat`, F5) sau din linia de comandă
(ținta `p15_oras_pastel`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
