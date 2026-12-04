# Proiect 3 – Submarin

Un submarin navighează la suprafața oceanului, se scufundă și explorează fundul mării, apoi revine la suprafață.

**Nivel:** Mare. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Ocean cu valuri, desenat cu un shader propriu (ca la laboratorul 12), pe o grilă care urmărește camera.
2. Submarinul construit din piese, cu elicea animată.
3. Comenzi pentru motor, cârmă, scufundare și ieșire la suprafață.
4. Sub apă: ceață albastră, iar lumina scade cu adâncimea.
5. Deasupra apei: zi și noapte, cu nori.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Periscop (randare în textură)
- Sonar pe HUD
- Bule
- Fundul mării dintr-un heightmap
- Faruri spot noaptea
- Caustici

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Model de submarin propriu sau liber. Fundul mării poate fi procedural sau un heightmap.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geometry::Grid`, `Lathe`: grila oceanului și corpul submarinului
- `fx::DayNightCycle`, `SkyRenderer`, `CloudLayer`
- `fx::ParticleSystem`: bulele
- `hud::Gauge`, `hud::Bar`: adâncimea și viteza

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p03_submarin.bat`, F5) sau din linia de comandă
(ținta `p03_submarin`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
