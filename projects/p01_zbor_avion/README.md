# Proiect 1 – Zbor cu avionul

Un avion mic decolează de pe aeroportul Brașov–Ghimbav, survolează Țara Bârsei și aterizează înapoi pe pistă. Relieful e cel real, din SRTM.

**Nivel:** Mare. Face parte din **setul de bază** de 8 teme.

## Cerințe minime

1. Teren SRTM pentru zona aeroportului Ghimbav (`geo/brasov.r16`), cu pista (terenul nivelat sub ea), turnul de control și cel puțin 2 hangare.
2. Avionul construit din piese (fuselaj, aripi, ampenaj), cu elicea care se rotește după turație.
3. Zbor simplificat: viteză, tangaj, ruliu și girare. Avionul decolează, survolează zona și aterizează pe pistă.
4. Cameră în cockpit și cameră din exterior, comutate cu o tastă.
5. Zi și noapte, cu nori.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Lumini de pistă noaptea
- HUD cu altitudine, viteză și atitudine
- Umbre
- Ceață care depinde de altitudine
- Detectarea prăbușirii și resetarea zborului

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

`resources/geo/brasov.r16` (SRTM, domeniu public). Aeroportul este în jur de 45.7035 N, 25.5245 E; pista e orientată la aproximativ 030° / 210°. Modelele (avion, clădiri) sunt proprii sau cu licență liberă.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::LoadSrtm`, `geo::Crop`, `geo::ToHeightField`, `geo::GeoToLocal`: terenul și poziția aeroportului
- `HeightField::HeightAt`, `NormalAt`: înălțimea terenului sub avion
- `geometry::Lathe`, `Extrude`: fuselajul și aripile
- `fx::DayNightCycle`, `SkyRenderer`, `CloudLayer`: cerul și norii
- `hud::Gauge`, `AttitudeIndicator`, `HeadingTape`: bordul

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p01_zbor_avion.bat`, F5) sau din linia de comandă
(ținta `p01_zbor_avion`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
