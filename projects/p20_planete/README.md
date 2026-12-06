# Proiect 20 – Generator de planete

O aplicație care generează procedural planete pe care le poți explora: le vezi din spațiu, le rotești, aterizezi
și te plimbi pe ele. Aceeași valoare de pornire (seed) dă mereu aceeași planetă.

**Nivel:** Mare.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** planeta generată, în jurul unui soare, cu cer înstelat; la suprafață, cer cu nori și soare.

## Cerințe minime

1. **Generarea planetelor** din cod, dintr-un seed: seed diferit înseamnă planetă diferită, iar același seed dă
   aceeași planetă. Un buton generează o planetă nouă.
2. **Vizualizarea:** planeta este un obiect 3D sferic, dar nu o sferă perfectă: are denivelări, munți, văi și
   zone plane. Topologia (rețeaua de triunghiuri) este optimizată.
3. **Biomuri:** cel puțin pădure, câmpie, ocean, deșert, junglă și tundră.
4. **Explorarea:** utilizatorul rotește planeta, aterizează și merge pe ea. Zonele din jurul lui se încarcă
   dinamic, ca să nu se consume resurse pentru toată planeta.
5. **Interfața:** panou cu butonul de generare, seed-ul planetei și informații generale despre ea.
6. **Performanță:** cel puțin 60 FPS, cu gestionarea memoriei, pooling de obiecte și nivel de detaliu după
   distanță. O planetă se generează în cel mult 10 secunde.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Atmosferă vizibilă din spațiu (un inel albastru, mai intens la margine)
- Apă animată, cu valuri și reflexii
- Mai multe planete și o lună în același sistem, cu zbor între ele
- Peșteri sau stânci generate cu zgomot 3D
- Hartă a biomurilor (textură 2D a planetei) în interfață
- Faună: animale care se plimbă în biomul lor

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/oras`: copaci (`grass-trees`, `grass-trees-tall`), iarbă; `Fox`: animale; `satelit`: nava de
  aterizare; `oras/flag.glb`: steag de explorator.
- `resources/sounds`: `muzica_ambient.ogg` (în spațiu), `vant.ogg`, `pasari.ogg`, `valuri.ogg`, `pasi.ogg`,
  `saritura.ogg`, `aterizare.ogg`.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `PerlinNoise(seed)`: `Noise(x, y, z)` 3D, cu valori în [0, 1], din care se construiesc relieful și clima
- `Mesh::UpdateVertices`: un mesh existent primește vârfuri noi (pentru pooling)
- `fx::SkyRenderer` (stele în spațiu, cer cu soare la suprafață), `fx::CloudLayer`, `fx::SceneShader`
- `Model` (Assimp), `audio::AudioEngine` și `audio::Sound`

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: o sferă cu relief simplu din zgomot Perlin, rotită cu
mouse-ul, cu butoanele de generare. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi
`build/vs/Solutii/p20_planete.bat`, F5) sau din linia de comandă (ținta `p20_planete`). Codul nou îl scrieți în
`starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (generare, biomuri, aterizare) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
