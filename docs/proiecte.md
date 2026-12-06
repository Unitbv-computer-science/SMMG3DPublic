# Proiectele de semestru: reguli, etape și kit-ul din engine

Temele și cerințele lor sunt în [projects/README.md](../projects/README.md). Aici sunt regulile comune, etapele,
compilarea și ce oferă engine-ul tuturor echipelor.

## Reguli

- **Echipe de 3 studenți:** un căpitan și doi coechipieri. Într-o grupă fiecare echipă are altă temă; aceeași temă
  este lucrată de câte o echipă din fiecare grupă.
- **Setul de bază** are 8 teme (1, 2, 3, 8, 10, 12, 17, 18). O echipă poate alege în locul temei din setul de bază
  una dintre celelalte 18, dacă nicio altă echipă din grupă nu a ales-o.
- **Cerințe:** fiecare proiect îndeplinește cerințele comune și cerințele temei din
  [projects/README.md](../projects/README.md); temele 1–18 au și extensii, din care echipa face cel puțin trei,
  câte una pentru fiecare membru.
- **Repository:** faceți un fork al SMMG3DPublic și lucrați în `projects/<tema>/starter/`. Puteți adăuga fișiere
  `.cpp`, `.h`, un folder `shaders/` și resurse proprii în folderul proiectului. Nu modificați engine-ul; dacă aveți
  nevoie de ceva în plus, scrieți codul în proiect.
- **Contribuția individuală** se vede în commit-uri: fiecare membru face commit-uri cu contul lui.
- **AI-ul este permis**, dar la prezentare fiecare student explică orice parte din cod aleasă de cadrul didactic.
- **Licențe:** doar date și modele libere (CC0, CC-BY, domeniu public, ODbL cu mențiune). Fiecare proiect are un
  `CREDITS.md` cu sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date. Temele „inspirate”
  (Războiul stelelor, Stăpânul Inelelor, Barbie) folosesc modele proprii sau libere, fără modele extrase din jocuri
  sau filme și fără logo-uri.

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (simulare, control, coliziuni) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

Evaluarea folosește cele 6 criterii din [projects/README.md](../projects/README.md#criterii-de-evaluare).

## Compilare și rulare

- **Visual Studio:** `Visual_Studio.bat` din rădăcina repository-ului, apoi `build/vs/Solutii/<tema>.bat` (de
  exemplu `p01_zbor_avion.bat`) și F5. Soluția conține proiectul vostru și engine-ul.
- **Linie de comandă:** `cmake --preset linux` (sau `windows`), apoi `cmake --build build/linux --target <tema>`.

## Kit-ul de proiect din engine

Toate echipele au același engine; nimic din el nu este specific unei teme. Pe lângă ce ați folosit la laborator:

| Ce | Unde | Pentru ce |
| --- | --- | --- |
| `geo::LoadSrtm`, `Crop`, `ToHeightField`, `GeoToLocal`, `LocalToGeo`, `LatLonToSphere` | `smmg/geo/Srtm.h` | Relief real din SRTM, conversii latitudine/longitudine – metri |
| `geo::HeightField` (`HeightAt`, `NormalAt`, `Raycast`) | `smmg/geo/HeightField.h` | Înălțimea terenului, coliziunea cu terenul |
| `geo::LoadGeoJson` | `smmg/geo/GeoJson.h` | Contururi, trasee și puncte (granițe, capitale, cale ferată, OSM) |
| `geometry::Terrain`, `Lathe`, `Tube`, `Ribbon`, `Extrude`, `Cone`, `Torus`, `Disk` | `smmg/renderer/GeometryGenerator.h` | Teren, corpuri de rotație, cabluri și șine, drumuri, clădiri din contur |
| `Spline` (`PositionAt`, `TangentAt`, `FrameAt`, `Sample`, `ClosestDistance`) | `smmg/scene/Spline.h` | Trasee: tren, avion la rulare, adversari, drumuri, tururi cu camera |
| `AABB`, `Sphere`, `Ray`, `Intersect`, `Overlaps`, `PushOut`, `ScreenRay` | `smmg/scene/Collision.h` | Coliziuni, click pe obiecte |
| `fx::DayNightCycle`, `SkyRenderer`, `SkyState` | `smmg/fx/Sky.h` | Cer zi–noapte cu soare, lună și stele |
| `fx::CloudLayer` | `smmg/fx/Clouds.h` | Nori |
| `fx::ParticleSystem` | `smmg/fx/Particles.h` | Fum, praf, bule, explozii, zăpadă |
| `fx::BillboardBatch` | `smmg/fx/Billboards.h` | Lumini văzute de departe, sprite-uri |
| `fx::SceneShader`, `Material` | `smmg/fx/SceneShader.h` | Shader de scenă simplu (o lumină direcțională, ceață), ca punct de plecare |
| `hud::Label`, `Gauge`, `Bar`, `AttitudeIndicator`, `HeadingTape` | `smmg/ui/Hud.h` | Etichete în scenă, bord, HUD |
| `PerlinNoise` (`Noise`, `Fbm`) | `smmg/procedural/PerlinNoise.h` | Teren procedural, variație de culoare |
| `Model` (`ForEachPart`, `BoundsMin`, `BoundsMax`), `SceneShader::Draw(model, ...)` | `smmg/renderer/Model.h` | Modele încărcate din fișiere (OBJ, glTF, FBX), cu texturi |
| `audio::AudioEngine` (`Play`, `PlayAt`, `SetListener`), `audio::Sound` | `smmg/audio/Audio.h` | Sunet: efecte, bucle, sunete 3D după distanță |
| `ui::SimulationPanel`, `SimulationControls` | `smmg/ui/SimulationPanel.h` | Start, pauză, reset, viteza simulării, tabel de statistici |

Exemplul `examples/kit_demo` le folosește pe toate într-o singură scenă (Tâmpa cu imagine satelitară, cer, nori,
fum, un traseu cu un vehicul, HUD). Exemplul `examples/resurse_demo` arată modelele, sunetele și panoul de simulare.

Modelele și sunetele comune sunt în `resources/models` și `resources/sounds`, cu sursa și licența fiecăruia
([modele](../resources/models/README.md), [sunete](../resources/sounds/README.md)).

Lumini multiple, umbrele, instanțierea și post-procesarea nu sunt în kit: se învață la laboratoarele 6, 8, 9 și 10,
iar fiecare echipă le scrie în proiectul ei.

Datele geografice comune sunt în `resources/geo` (vezi [resources/geo/README.md](../resources/geo/README.md)).
