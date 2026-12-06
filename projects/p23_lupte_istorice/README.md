# Proiect 23 – Recrearea luptelor istorice

O aplicație care simulează o luptă istorică. Utilizatorul pregătește câmpul de luptă, armatele și condițiile, apoi
armatele luptă singure, după tactici prestabilite și un AI de luptă. Simularea trebuie să fie plauzibilă istoric,
chiar dacă nu este perfect exactă (de exemplu Hastings 1066, Rovine 1395, Waterloo 1815).

**Nivel:** Mare.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** câmpul de luptă pe relief, cu cer și nori; unitățile se desenează instanțiat.

## Cerințe minime

1. **Editorul câmpului de luptă:** utilizatorul configurează terenul (relief, păduri, mlaștini), poziția armatelor
   și obiectivele.
2. **Compoziția armatelor:** tipurile de unități din fiecare armată: infanterie, cavalerie și arcași (sau unități
   echivalente cu atac la distanță).
3. **AI-ul unităților:** comportament autonom: se deplasează spre inamic, atacă atunci când sunt destul de aproape,
   se opresc când sunt blocate.
4. **Parametrii de tactică**, schimbați înainte de luptă: mărimea armatelor, formația, moralul, vremea, plasarea
   inițială și avantajele de teren.
5. **Simularea luptei:** bătălia începe singură când armatele intră în contact. Rezultatul unei lovituri ține cont
   de puterea de atac, distanța de atac, apărare, acuratețe și modificatorii de teren.
6. **Interfața:** butoane de start, pauză și resetare și un slider pentru viteza simulării.
7. **Statistici în timp real:** soldații rămași din fiecare tip de unitate, răniții, timpul scurs și suprafața de
   teren controlată de fiecare armată.
8. **Performanța:** cel puțin 100 de unități, fără probleme de performanță.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Comandantul fiecărei armate, care ridică moralul regimentelor din jur și poate fi ucis
- Ordine date în timpul luptei: regimentul selectat atacă o țintă sau se retrage
- Retragerea simulată (ca la Hastings), care atrage inamicul din poziție
- Artilerie sau catapulte, cu proiectile balistice și cratere
- Reluarea bătăliei (replay) cu camera liberă
- Animații pentru mers, atac și cădere (skinning sau modele pe părți)

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/lupta`: infanterist (scut și suliță), arcaș, călăreț și steag, fiecare în două culori (roșu și
  albastru), plus o săgeată, generate cu `tools/make_soldiers.py` (CC0). Au aceeași textură, deci se pot desena
  instanțiat. Au fața spre +Z și originea la picioare.
- `resources/models/oras`: copaci (`grass-trees-tall`), case (fermele de la Waterloo), steag (obiective).
- `resources/sounds`: `pasi.ogg` (marș), `lovitura.ogg` (lupta corp la corp), `atac.ogg` (șarja), `impact.ogg`
  (săgeți), `ploaie.ogg`, `tunet.ogg`, `vant.ogg`, `clopot.ogg` (sfârșitul bătăliei).

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `geo::HeightField` (`HeightAt`, `NormalAt`, `Raycast`) și `geometry::Terrain`: relieful, editat cu pensula, și
  punctul de sub mouse
- `Mesh::DrawInstanced`: sute de soldați și săgeți cu câte un apel de desenare
- `fx::ParticleSystem`: ploaia, praful, fumul
- `ui::SimulationPanel`: start, pauză, reset și viteza simulării
- `Model` (Assimp), `fx::SceneShader`, `fx::SkyRenderer`, `fx::CloudLayer`, `fx::DayNightCycle`, `hud::Label`
- `audio::AudioEngine` și `audio::Sound`: sunete 3D

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: un câmp cu un deal, două armate mici (roșie și
albastră) desenate cu câte un apel pentru fiecare soldat și un panou gol. Porniți-l din Visual Studio
(`Visual_Studio.bat`, apoi `build/vs/Solutii/p23_lupte_istorice.bat`, F5) sau din linia de comandă (ținta
`p23_lupte_istorice`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (AI-ul unităților, lupta) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
