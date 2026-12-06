# Proiect 26 – Hartă dinamică

Un modul de hartă care arată scena curentă văzută de sus, într-o interfață 2D: harta mică din colț sau harta pe
tot ecranul, cu jucătorul, personajele, sarcinile și locațiile, cu zoom, două moduri de orientare, navigație spre
un obiectiv și fog of war. Modulul trebuie să poată fi folosit și în alte proiecte.

**Nivel:** Mediu.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** un oraș sau o pădure explorată la persoana a treia, cu personaje (NPC) și obiective.

## Cerințe minime

1. **Randarea:** harta conține o reprezentare a scenei active și se actualizează odată cu deplasarea jucătorului.
2. **Urmărirea jucătorului:** simbolul jucătorului stă pe hartă exact unde este jucătorul în scenă și arată și
   orientarea lui (de exemplu un triunghi). Harta urmărește implicit jucătorul; ținta urmărită se poate schimba
   (jucătorul, un NPC).
3. **Moduri de orientare:** după jucător (simbolul lui este mereu orientat în sus, iar harta se rotește în jurul lui)
   și spre nord (harta rămâne fixă, iar simbolul jucătorului se rotește).
4. **Zoom:** dintr-un slider și din rotița mouse-ului, între o limită minimă și una maximă.
5. **Iconițe:** configurabile (formă, culoare, mărime), pentru jucător, alte personaje, sarcini/obiective și locații.
6. **Iconițe dinamice:** iconițele apar și dispar în timpul jocului. De exemplu iconița unei sarcini apare când
   sarcina începe și dispare când se termină; când jucătorul intră într-o locație nouă, apar personajele de acolo.
7. **Filtrul de distanță:** se afișează doar iconițele aflate până la o anumită distanță, cu raza configurabilă.
8. **Direcția:** jucătorul alege un obiectiv, iar harta arată distanța și direcția până la el.
9. **Limitele hărții:** o iconiță care iese din zona vizibilă a hărții dispare treptat, nu instantaneu.
10. **Fog of war:** zonele neexplorate sunt ascunse; terenul prin care trece jucătorul devine treptat vizibil.
11. **Interfața:** slider pentru zoom, comutatoare pentru afișarea hărții, pentru harta mică / pe tot ecranul și
    pentru modul de orientare, plus scurtături de la tastatură configurabile pentru aceste comenzi.

Modulul hărții stă în fișiere separate (de exemplu `Harta.h`, `Harta.cpp` și shaderele lui), fără dependențe de
scena voastră: proiectul gazdă îi spune ce urmărește, îi dă o funcție care desenează lumea și lista de iconițe.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Marcaj al obiectivului și în lumea 3D (un simbol deasupra lui, vizibil de departe)
- Drumul cel mai scurt spre obiectiv (A* pe o grilă sau pe graful drumurilor), desenat pe hartă
- Puncte de reper puse de jucător cu click pe hartă
- Busolă în partea de sus a ecranului, cu direcțiile și obiectivele
- Stil desenat de mână pentru hartă (contururi, hașuri, culori de pergament) într-un shader de post-procesare
- Salvarea zonelor explorate și a setărilor hărții între rulări
- Etaje sau zone interioare: harta se schimbă când jucătorul intră într-o clădire

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/oras`: case, garaj, fântâna din piață.
- `resources/models/sat`: săteni (hangiu, fierar, negustoreasă, strajer, bătrân), călătorul (jucătorul), masă,
  bancă, butoi, tarabă.
- `resources/fonts/DejaVuSerif-ro.ttf`: font cu diacritice pentru interfață și etichetele de pe hartă.
- `resources/sounds`: `pasi.ogg`, `pasari.ogg`, `valuri.ogg`, `clopot.ogg`, `moneda.ogg`.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `gl::Framebuffer`: textura în care se randează harta; `ImGui::Image` / `ImDrawList::AddImage` o afișează
- `ImDrawList`: iconițele, săgețile, textul, scara și nordul desenate peste hartă
- `fx::SceneShader` (are și `Begin(view, projection, eye, ...)` pentru o cameră proprie, de exemplu ortografică)
- `Model` (Assimp), `geometry::Grid`, `Box`, `Disk`, `Cone`, `Mesh::DrawInstanced` pentru mulți copaci
- `fx::SkyRenderer`, `fx::CloudLayer`, `fx::DayNightCycle`
- `audio::AudioEngine` și `audio::Sound`: pași, ambianță, sunete la descoperirea unei locații

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: un sat cu case, doi săteni și călătorul, care merge
cu W A S D, cu camera în spatele lui. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi
`build/vs/Solutii/p26_harta.bat`, F5) sau din linia de comandă (ținta `p26_harta`). Codul nou îl scrieți în
`starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (harta randată de sus, simbolul jucătorului, zoom, orientarea) |
| 3 | S11 | Umbre, cer cu nori și soare, iconițele, navigația, fog of war, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
