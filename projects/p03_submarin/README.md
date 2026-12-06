# Proiect 3 – Submarin

Un submarin navighează la suprafața oceanului, se scufundă și explorează fundul mării, apoi revine la suprafață.

**Nivel:** Mare. Face parte din **setul de bază** de 8 teme.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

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

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p03_submarin.bat`, F5) sau din linia de comandă
(ținta `p03_submarin`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
