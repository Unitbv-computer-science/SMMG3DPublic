# Proiect 24 – Modul de dialog

Un modul care permite crearea, editarea și afișarea dialogurilor într-un program: redarea dialogului, mai multe
variante de răspuns, ramuri, condiții, evenimente și persistență. Modulul se demonstrează într-un sat sau un han
cu personaje 3D.

**Nivel:** Mediu.

## Cerințe comune

Pe lângă cerințele de mai jos, proiectul îndeplinește cerințele comune tuturor temelor (cameră 3D, mesh-uri
texturate încărcate din fișiere, lumină, umbre în shadere, cer cu nori și soare, sunet, 60 FPS), descrise în
[projects/README.md](../README.md#cerințe-comune-tuturor-proiectelor).

**Scena 3D:** un sat sau un han cu personaje 3D; camera se apropie de personajul care vorbește.

## Cerințe minime

1. **Modelul de date:** dialogul se păstrează separat de cod, într-un fișier binar. Fiecare nod are textul replicii,
   nodul următor, emițătorul (dacă există) și lista alegerilor (dacă există). Un nod de narațiune nu are emițător.
2. **Interfața:** numele emițătorului, portretul (opțional, cu un comutator), textul, variantele de răspuns și
   butonul de continuare. Proiectul vine cu cel puțin un design propriu pentru cutia de dialog și celelalte
   elemente grafice, făcut în Blender sau în alt program de design.
3. **Dialog ramificat:** jucătorul alege una dintre variantele de răspuns, iar dialogul continuă pe ramura aleasă.
4. **Dialog condiționat:** o variantă poate depinde de o condiție, de exemplu ca jucătorul să aibă un obiect, să fi
   terminat o sarcină sau să fi ales o anumită variantă într-o conversație anterioară.
5. **Evenimente de dialog:** dialogul poate porni sau termina o sarcină, poate da sau lua un obiect, poate deschide
   magazinul sau poate crește experiența jucătorului.
6. **Persistență:** starea dialogului se salvează (conversația curentă, variantele alese, conversațiile terminate).
7. **Editorul vizual:** dialogul se vede ca graf de noduri; alegând un nod, programatorul editează dialogul lui.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Voci: fiecare replică are un fișier de sunet, sau un sunet scurt pe literă, cu tonul emițătorului
- Animații ale personajelor în timpul replicii (gesturi, mișcarea capului)
- Mai multe limbi pentru același dialog (texte separate de structura grafului)
- Validarea grafului în editor: noduri la care nu se ajunge, legături rupte, bucle fără ieșire
- Variabile în text (numele jucătorului, numărul de galbeni)
- Exportul dialogului într-un format text (JSON) pentru versionare, pe lângă fișierul binar

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

- `resources/models/sat`: hangiu, fierar, negustoreasă, strajer, bătrân, călătorul (jucătorul), masă, bancă, butoi
  și tarabă, generate cu `tools/make_villagers.py` (CC0). Personajele au fața spre +Z și originea la picioare.
- `resources/models/oras`: case, fierăria (garajul), fântâna, copaci, steag.
- `resources/textures/dialog`: un exemplu de cutie de dialog (9-slice), butoane și rama portretului (CC0). Pentru
  cerința 2 faceți-vă propriul design.
- `resources/fonts/DejaVuSerif-ro.ttf`: font cu diacritice românești (vezi `resources/fonts/README.md`).
- `resources/sounds`: `pasari.ogg`, `valuri.ogg` (fântâna), `foc.ogg` (fierăria), `pasi.ogg`, `moneda.ogg`,
  `clopot.ogg`, `saritura.ogg`.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- ImGui (`ImDrawList`, `ImGui::Image`): cutia de dialog cu texturi proprii și graful de noduri din editor
- `gl::Framebuffer`: portretul, randat live dintr-o cameră pusă în fața personajului
- `Model` (Assimp), `fx::SceneShader`, `fx::SkyRenderer`, `fx::CloudLayer`, `fx::DayNightCycle`, `hud::Label`
- `audio::AudioEngine` și `audio::Sound`: sunete 3D

Lista completă a kit-ului de proiect este în [docs/proiecte.md](../../docs/proiecte.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: satul cu cinci săteni și călătorul (W A S D), fontul cu
diacritice și o cutie de dialog simplă, cu o replică scrisă în cod, care apare la tasta E lângă un sătean. Porniți-l
din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p24_dialog.bat`, F5) sau din linia de comandă
(ținta `p24_dialog`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Scena, camera, primele modele încărcate din fișiere |
| 2 | S8 | Texturi, iluminare, sunet, logica temei (fișierul de dialog, ramuri, condiții) |
| 3 | S11 | Umbre, cer cu nori și soare, interfața, editorul, cerințele temei aproape complete |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

Proiectul se notează după cele 6 criterii din [projects/README.md](../README.md#criterii-de-evaluare): număr de
funcționalități 3D, comunicare, inovație, lucru în echipă, calitate/acuratețe și focalizare pe rezultate.

Regulile comune (echipe, fork, AI, licențe) sunt în [docs/proiecte.md](../../docs/proiecte.md).
