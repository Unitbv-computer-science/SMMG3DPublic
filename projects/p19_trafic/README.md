# Proiect 19 – Simulator de trafic

Un cartier cu străzi, intersecții și semafoare, în care vehiculele circulă singure: își aleg o destinație, își
calculează ruta și respectă regulile de circulație. Accentul cade pe corectitudinea și realismul simulării.

**Nivel:** Mediu.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** un cartier cu cel puțin 8 străzi și 4 intersecții, semafoare și vehicule încărcate din fișiere.

## Cerințe minime

1. **Rețeaua de drumuri:** un graf de străzi (drepte sau curbe), cel puțin 8 străzi și 4 intersecții, cu mai
   multe rute posibile între două puncte.
2. **Vehicule autonome:** fiecare vehicul apare în scenă, își alege o destinație, merge spre ea și ajunge. La
   sosire dispare sau primește o destinație nouă.
3. **Planificarea rutelor** cu unul dintre algoritmii A*, Dijkstra, BFS sau un grid de navigare.
4. **Regulile de circulație:** mersul pe bandă, oprirea la roșu, plecarea la verde, evitarea coliziunilor și
   prioritatea de dreapta.
5. **Intersecții** cu sau fără semafor. Semafoarele schimbă singure culorile.
6. **Evitarea coliziunilor:** vehiculele frânează, nu intră unul în altul și păstrează distanța regulamentară.
7. **Controlul simulării:** butoane Start, Pauză și Reset și un slider pentru viteza simulării.
8. **Panoul de statistici:** numărul de vehicule, durata medie a unei curse, timpul de așteptare în intersecții,
   numărul de curse terminate și viteza medie.
9. **Performanță:** cel puțin 60 FPS cu 20 de vehicule.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Alegerea algoritmului de rută din interfață, cu numărul de noduri explorate pentru fiecare
- Unda verde: semafoarele succesive decalate astfel încât un vehicul să prindă verde
- Rute care ocolesc aglomerația (costul unei străzi crește cu numărul de vehicule de pe ea)
- Pietoni pe trecerile de pietoni și buton de cerere la semafor
- Noapte cu farurile și stopurile vehiculelor aprinse
- Camera care urmărește un vehicul ales, cu ruta lui desenată pe drum

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/vehicule` (4 camioane) și `CesiumMilkTruck`: vehiculele. Toate au fața spre +Z.
- `resources/models/oras`: clădiri, garaj, copaci, fântână, felinare.
- `resources/sounds`: `motor.ogg`, `claxon.ogg`, `derapaj.ogg`, `ambienta_oras.ogg`.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `ui::SimulationPanel` și `ui::SimulationControls`: Start, Pauză, Reset, viteza simulării și tabelul de statistici
- `Spline` (`PositionAt`, `FrameAt`): străzi curbe și traiectoria prin intersecție
- `Model` (Assimp), `fx::SceneShader`, `fx::SkyRenderer`, `fx::CloudLayer`, `fx::DayNightCycle`
- `audio::AudioEngine` și `audio::Sound`: sunete 3D pentru motoare și claxoane
- `hud::Label`: etichete deasupra vehiculelor

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: două străzi, un camion care merge pe una dintre ele,
cerul și panoul de simulare. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p19_trafic.bat`, F5)
sau din linia de comandă (ținta `p19_trafic`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`,
`.h` și un folder `shaders/`).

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
