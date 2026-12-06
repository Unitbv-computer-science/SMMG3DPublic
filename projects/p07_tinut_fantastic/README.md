# Proiect 7 – Scene din „Stăpânul Inelelor” (inspirat)

Un ținut fantastic cu două fețe: o vale verde cu un sat și un ținut vulcanic cu un râu de lavă.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

## Cerințe minime

1. Teren cu doi biomi (de exemplu dealuri verzi și câmpii vulcanice), cu culori diferite.
2. Cel puțin 5 modele diferite, așezate pe teren (case, copaci, un turn, un pod etc.).
3. Lavă sau foc emisiv, animat cu un shader propriu.
4. Cer cu ciclu zi–noapte și nori.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Particule de cenușă și scântei
- Râu cu apă
- Ceață
- Turn cu lumină pulsatorie

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modele proprii sau libere. Nu se folosesc modele extrase din jocuri sau filme și nici logo-uri.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `PerlinNoise::Fbm`: terenul
- `geometry::Terrain`, `Ribbon`, `Lathe`, `Cone`: terenul, râul de lavă, turnul
- `Spline`: traseul râului
- `fx::ParticleSystem`, `CloudLayer`, `DayNightCycle`

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p07_tinut_fantastic.bat`, F5) sau din linia de comandă
(ținta `p07_tinut_fantastic`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
