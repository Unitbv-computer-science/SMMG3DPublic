# Proiect 5 – Scene din „Războiul stelelor” (inspirat)

O bătălie în spațiu: nave de vânătoare printr-un câmp de asteroizi, o navă mare și lasere care strălucesc.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Spațiu cu stele, o planetă și un soare.
2. Cel puțin 2 nave cu piese mobile (de exemplu aripi care se deschid, turele care se rotesc). Nava jucătorului este controlată cu cuaternioni, iar o cameră o urmărește.
3. Câmp de asteroizi desenat instanțiat (`glDrawElementsInstanced`).
4. Lasere strălucitoare cu bloom: scena randată într-un framebuffer RGBA16F, extragerea zonelor luminoase, blur, compunere.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Salt în hiperspațiu (post-procesare)
- Coliziune laser – asteroid
- Umbre de la stea
- Planetă cu atmosferă
- Nave inamice care atacă

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Modele proprii sau libere. Nu se folosesc modele extrase din jocuri sau filme și nici logo-uri.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `fx::SkyRenderer` cu `starVisibility = 1`: stelele
- `gl::Framebuffer` (RGBA16F): bloom
- `PerlinNoise`: asteroizi deformați
- `Intersect(Ray, Sphere)`: loviturile
- `fx::ParticleSystem`: explozii și flacăra motoarelor

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p05_spatiu.bat`, F5) sau din linia de comandă
(ținta `p05_spatiu`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
