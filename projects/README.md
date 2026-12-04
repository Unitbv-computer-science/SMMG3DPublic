# Proiectele de semestru

18 teme de proiect, construite pe engine-ul cursului. Fiecare temă are o fișă (`README.md` din folderul ei) cu
cerințele minime, extensiile, datele și ce oferă engine-ul, plus un schelet (`starter/`) care se compilează și
rulează din prima.

| Temă | Nivel | Set de bază | Folder / țintă |
| --- | --- | --- | --- |
| [Proiect 1 – Zbor cu avionul](p01_zbor_avion/README.md) | Mare | da | `p01_zbor_avion` |
| [Proiect 2 – Relief SRTM colorat după altitudine](p02_relief_srtm/README.md) | Mic–mediu | da | `p02_relief_srtm` |
| [Proiect 3 – Submarin](p03_submarin/README.md) | Mare | da | `p03_submarin` |
| [Proiect 4 – Relief real Brașov cu textură satelitară](p04_brasov_satelit/README.md) | Mediu |  | `p04_brasov_satelit` |
| [Proiect 5 – Scene din „Războiul stelelor” (inspirat)](p05_spatiu/README.md) | Mediu |  | `p05_spatiu` |
| [Proiect 6 – Ocean, Titanic și iceberg](p06_ocean_iceberg/README.md) | Mediu–mare |  | `p06_ocean_iceberg` |
| [Proiect 7 – Scene din „Stăpânul Inelelor” (inspirat)](p07_tinut_fantastic/README.md) | Mediu |  | `p07_tinut_fantastic` |
| [Proiect 8 – Oraș: București sau Brașov](p08_oras/README.md) | Mediu–mare | da | `p08_oras` |
| [Proiect 9 – Aeroportul Otopeni](p09_aeroport_otopeni/README.md) | Mediu |  | `p09_aeroport_otopeni` |
| [Proiect 10 – Trenul București–Brașov](p10_tren/README.md) | Mare | da | `p10_tren` |
| [Proiect 11 – Muzeu sau grădină zoologică](p11_muzeu/README.md) | Mediu |  | `p11_muzeu` |
| [Proiect 12 – Acvariu](p12_acvariu/README.md) | Mic–mediu | da | `p12_acvariu` |
| [Proiect 13 – Relief Bran–Fundata din SRTM](p13_bran_fundata/README.md) | Mediu |  | `p13_bran_fundata` |
| [Proiect 14 – Tancodrom](p14_tancodrom/README.md) | Mare |  | `p14_tancodrom` |
| [Proiect 15 – Oraș în stil Barbie Land (inspirat)](p15_oras_pastel/README.md) | Mic–mediu |  | `p15_oras_pastel` |
| [Proiect 16 – Oraș antic: Atena, Roma sau Pompei](p16_cetate_antica/README.md) | Mediu |  | `p16_cetate_antica` |
| [Proiect 17 – Karting la Prejmer](p17_karting_prejmer/README.md) | Mediu–mare | da | `p17_karting_prejmer` |
| [Proiect 18 – Globul Pământului](p18_globul/README.md) | Mediu | da | `p18_globul` |

## Reguli

- **Echipe de 3 studenți:** un căpitan și doi coechipieri. Într-o grupă fiecare echipă are altă temă; aceeași temă
  este lucrată de câte o echipă din fiecare grupă.
- **Setul de bază** are 8 teme (1, 2, 3, 8, 10, 12, 17, 18). O echipă poate alege în locul temei din setul de bază
  una dintre celelalte 10, dacă nicio altă echipă din grupă nu a ales-o.
- **Cerințe și extensii:** cerințele minime aduc punctajul de bază; pentru nota maximă echipa face cel puțin trei
  extensii, câte una pentru fiecare membru.
- **Repository:** faceți un fork al SMMG3DPublic și lucrați în `projects/<tema>/starter/`. Puteți adăuga fișiere
  `.cpp`, `.h`, un folder `shaders/` și resurse proprii în folderul proiectului. Nu modificați engine-ul; dacă aveți
  nevoie de ceva în plus, scrieți codul în proiect.
- **Contribuția individuală** se vede în commit-uri: fiecare membru face commit-uri cu contul lui.
- **AI-ul este permis**, dar la prezentare fiecare student explică orice parte din cod aleasă de cadrul didactic.
- **Licențe:** doar date și modele libere (CC0, CC-BY, domeniu public, ODbL cu mențiune). Fiecare proiect are un
  `CREDITS.md` cu sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date. Temele „inspirate”
  (Războiul stelelor, Stăpânul Inelelor, Barbie) folosesc modele proprii sau libere, fără modele extrase din jocuri
  sau filme și fără logo-uri.

## Etape și evaluare

| Etapa | Săptămâna | Ce arătați |
| --- | --- | --- |
| 1 | S5 | Terenul sau scena, camera și modelele provizorii |
| 2 | S8 | Texturi, iluminare, modelele finale, coliziuni |
| 3 | S11 | Umbre, cer zi–noapte, apă, nori sau post-procesare, după temă |
| Final | săptămâna de suport | Prezentarea de 10 minute, condusă de căpitan |

Nota proiectului: cerințele minime 50%, extensiile 25%, calitatea (cel puțin 30 FPS în laborator, fără erori OpenGL,
cod organizat pe engine) 10%, prezentarea și înțelegerea 15%. Proiectul reprezintă 40% din nota finală.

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

Exemplul `examples/kit_demo` le folosește pe toate într-o singură scenă (Tâmpa cu imagine satelitară, cer, nori,
fum, un traseu cu un vehicul, HUD).

Lumini multiple, umbrele, instanțierea și post-procesarea nu sunt în kit: se învață la laboratoarele 6, 8, 9 și 10,
iar fiecare echipă le scrie în proiectul ei.

Datele geografice comune sunt în `resources/geo` (vezi [resources/geo/README.md](../resources/geo/README.md)).

