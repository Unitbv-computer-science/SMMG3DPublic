# Proiect 16 – Oraș antic: Atena, Roma sau Pompei

O cetate antică cu temple, for și amfiteatru, cu sute de coloane.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Clădirile cetății: un templu cu colonade (Acropola), un for cu porticuri, un amfiteatru, case. Teren.
2. Toate coloanele desenate instanțiat (un buffer cu matricele lor, `glDrawElementsInstanced`).
3. Cer cu ciclu zi–noapte.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Comutare între reconstrucție și ruine
- Erupția Vezuviului, cu fum și ceață
- Ciclul zilei cu umbre lungi
- Torțe noaptea
- Tur cu camera pe un traseu

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modele libere sau procedurale.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geometry::Lathe`: coloana (bază, fus, capitel)
- `Mesh::DrawInstanced`: coloanele și copacii
- `fx::DayNightCycle`, `CloudLayer`
- `fx::ParticleSystem`: fum, torțe

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p16_cetate_antica.bat`, F5) sau din linia de comandă
(ținta `p16_cetate_antica`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
