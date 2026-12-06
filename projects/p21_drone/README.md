# Proiect 21 – Misiuni de drone

O aplicație în care utilizatorul programează misiuni pentru un grup de drone, într-un mediu 3D cu teren,
obstacole și alte obiecte zburătoare.

**Nivel:** Mare.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** teren cu dealuri, clădiri și copaci, cer cu nori; dronele și păsările sunt modele încărcate din fișiere.

## Cerințe minime

1. **Dronele:** un grup de cel puțin 15 drone zboară deasupra terenului, sincronizat, păstrând distanța între ele.
   Fiecare dronă are un video feed (imaginea camerei ei), arătat în panoul de control.
2. **Misiunile:** înainte de start, utilizatorul desenează pe teren traseul. Traseul se vede pe teren și poate fi
   ascuns. Misiunea se termină când grupul a parcurs tot traseul.
3. **Formațiile:** linie, V, cerc și grid, alese de utilizator. Dronele trec treptat (nu instantaneu) în noua
   formație. Dacă o dronă este doborâtă sau scoasă din grup, celelalte refac formația.
4. **Obstacolele terestre:** clădiri, copaci și dealuri. Dronele le ocolesc, păstrează o înălțime minimă deasupra
   terenului și urcă pentru a trece de un deal. La coliziune, drona este doborâtă.
5. **Obstacolele aeriene:** păsări pe care dronele încearcă să le evite (coliziunea doboară drona) și vânt dintr-o
   direcție, care schimbă viteza dronelor.
6. **Panoul de control:** butoane pentru misiune nouă și pentru start (după desenarea traseului), alegerea
   formației, afișarea sau ascunderea traseului și un bord cu fiecare dronă: activă sau nu, viteza, video feed.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Rafale de vânt și turbulențe între clădiri
- Bateria fiecărei drone și întoarcerea la bază când se descarcă
- Mai multe trasee salvate și reluate
- Ocolirea cu planificare (A* pe un grid 3D) în locul evitării locale
- Particule de fum și scântei la doborârea unei drone
- Noapte, cu ledurile dronelor aprinse și un reflector pe fiecare

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/drona`: drona, elicea ei (se rotește separat), pasărea și aripa ei (bate separat), generate
  cu `tools/make_drones.py` (CC0). Au fața spre +Z.
- `resources/models/oras`: clădiri, copaci, garaj, steag.
- `resources/sounds`: `zumzet.ogg` (dronele, cu tonul ridicat), `vant.ogg`, `pasari.ogg`, `explozie.ogg`, `clopot.ogg`.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::HeightField` (`HeightAt`, `NormalAt`, `Raycast`) și `geometry::Terrain`: terenul și punctul de sub mouse
- `gl::Framebuffer`: randarea camerei fiecărei drone într-o textură, afișată cu `ImGui::Image`
- `Model` (Assimp), `fx::SceneShader`, `fx::SkyRenderer`, `fx::CloudLayer`, `fx::DayNightCycle`
- `audio::AudioEngine` și `audio::Sound`: sunete 3D
- `hud::Label`: numele dronelor deasupra lor

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: terenul cu dealuri, 15 drone care stau pe loc, o
pasăre și o clădire. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p21_drone.bat`, F5)
sau din linia de comandă (ținta `p21_drone`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`,
`.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (formații, traseu, obstacole) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
