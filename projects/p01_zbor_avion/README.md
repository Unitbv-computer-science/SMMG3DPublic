# Proiect 1 – Zbor cu avionul

Un avion mic decolează de pe aeroportul Brașov–Ghimbav, survolează Țara Bârsei și aterizează înapoi pe pistă. Relieful e cel real, din SRTM.

**Nivel:** Mare. Face parte din **setul de bază** de 8 teme.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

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
- Ceață care depinde de altitudine
- Detectarea prăbușirii și resetarea zborului
- Vreme schimbătoare: ploaie, ceață sau vânt care împinge avionul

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

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p01_zbor_avion.bat`, F5) sau din linia de comandă
(ținta `p01_zbor_avion`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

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
