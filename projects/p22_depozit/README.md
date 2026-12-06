# Proiect 22 – Depozit inteligent

Un depozit automat în care roboți autonomi duc produsele între stațiile de primire, rafturi și stațiile de
expediere, fără să se ciocnească și cu sarcinile împărțite cât mai eficient. Utilizatorul configurează planul
depozitului, gestionează inventarul, generează comenzi și urmărește activitatea roboților și performanța.

**Nivel:** Mediu.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor). Depozitul este o hală închisă, deci nu are
nevoie de cer și nori.

**Scena 3D:** o hală închisă, cu lumini în tavan, rafturi, stații și roboți încărcați din fișiere.

## Cerințe minime

1. **Planul depozitului:** cel puțin 50 de rafturi, 2 stații de primire, 2 stații de expediere și culoarele de
   transport, reprezentate ca un graf sau un grid navigabil.
2. **Inventarul:** fiecare produs are id, nume, cantitate și locația din depozit. Utilizatorul poate adăuga și
   șterge produse și poate genera comenzi de primire și de expediere.
3. **Roboți autonomi** (cel puțin 5): primesc sarcini, merg la destinație printre rafturi, iau produsul (de la
   stația de primire sau de pe raft), îl lasă (pe raft sau la stația de expediere) și apoi sunt gata pentru o
   sarcină nouă.
4. **Navigarea** cu unul dintre algoritmii A*, Dijkstra, BFS sau un grid de navigare.
5. **Programarea sarcinilor:** comenzile generează sarcini de primire și de expediere, pe care sistemul le dă
   roboților după o strategie: cel mai apropiat robot, primul robot liber, coadă de priorități sau cea mai scurtă
   estimare de terminare.
6. **Evitarea coliziunilor:** rezervarea celulelor, așteptarea la intersecții, replanificarea, evitarea locală sau
   reguli de trafic.
7. **Controlul simulării:** butoane Start, Pauză și Reset și un slider pentru viteza simulării.
8. **Panoul de statistici, în timp real:** roboții activi, comenzile terminate, comenzile în așteptare, timpul
   mediu de livrare și distanța parcursă de fiecare robot.
9. **Performanță:** fără scăderi de FPS cu cel puțin 10 roboți, 200 de produse în inventar și comenzi generate
   continuu.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Alegerea strategiei de alocare din interfață și compararea timpilor de livrare
- Planul depozitului modificabil din interfață (numărul de rânduri, rafturi, stații și roboți)
- Stație de încărcare: bateria roboților scade și ei merg singuri la încărcat
- Rezervări în spațiu și timp (A* cu timp) în locul așteptării la celula ocupată
- Harta de căldură a culoarelor aglomerate, desenată pe podea
- Comenzi cu mai multe produse, culese de același robot pe un singur traseu

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/depozit`: raft (2,7 × 3 × 1,1 m, 4 niveluri), robot (fața spre +Z), cutie, palet și bandă
  transportoare, cu o textură comună. Sunt generate cu `tools/make_warehouse.py` (CC0); scriptul se poate modifica
  pentru alte modele.
- `resources/sounds`: `zumzet.ogg` (ventilația halei), `motor.ogg` (motoarele, cu tonul ridicat), `moneda.ogg`
  (semnal la livrare).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `ui::SimulationPanel` și `ui::SimulationControls`: Start, Pauză, Reset, viteza simulării și tabelul de statistici
- `Model` (Assimp) și `Model::ForEachPart`, pentru desenarea instanțiată a cutiilor
- `fx::SceneShader` (punct de plecare pentru iluminare; lămpile din tavan și umbrele le scrieți în shader-ul vostru)
- `audio::AudioEngine` și `audio::Sound`: sunete 3D pentru motoarele roboților
- `hud::Label`: numele roboților și ale stațiilor deasupra lor
- Dear ImGui (tabele, butoane) pentru inventar și lista roboților

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: un rând de rafturi, un robot care merge pe culoar și
panoul de simulare. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p22_depozit.bat`, F5)
sau din linia de comandă (ținta `p22_depozit`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`,
`.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (simulare, control, coliziuni) |
| 3 | S11 | Umbre, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
