# Proiect 11 – Muzeu sau grădină zoologică

O vizită la persoana întâi printr-un muzeu cu mai multe săli.

**Nivel:** Mediu. Este o temă la alegere, în locul uneia din setul de bază.

## Cerințe minime

1. Interior cu cel puțin 3 săli legate prin uși.
2. Exponate pe socluri și vitrine transparente (blending, sortare de la spate la față).
3. Plimbare la persoana întâi, cu coliziune cu pereții.
4. Spoturi pe exponate.
5. Eticheta fiecărui exponat.

Locurile de completat din schelet sunt marcate în cod cu `TODO (cerinta N)`, cu numărul cerinței de mai sus.

## Extensii (la alegere, cel puțin trei)

- Animație de aripi sau de mers prin graf de scenă
- Tur ghidat pe un traseu
- Umbre
- Podea lucioasă cu reflexii
- Variantă: muzeu în aer liber, pe teren

Puteți propune și alte extensii, de dificultate asemănătoare, cu acordul cadrului didactic.

## Date și modele

Smithsonian 3D (CC0) pentru schelete și fosile; alte modele proprii sau libere.

Treceți în `CREDITS.md` (în folderul proiectului) sursa și licența fiecărui model, fiecărei texturi și fiecărui set de date.

## Ce vă dă engine-ul

- `AABB`, `PushOut`: pereții
- `hud::Label`: etichetele
- `Spline`: turul ghidat
- `Model` (Assimp): exponate din fișiere glTF / OBJ

Lista completă a kit-ului de proiect este în [projects/README.md](../README.md#kit-ul-de-proiect-din-engine).

## Punctul de plecare

Scheletul din `starter/` se compilează și rulează din prima: încarcă datele, pune o cameră și desenează o scenă
minimă. Porniți-l din Visual Studio (`Visual_Studio.bat`, apoi `build/vs/Solutii/p11_muzeu.bat`, F5) sau din linia de comandă
(ținta `p11_muzeu`). Codul nou îl scrieți în `starter/` (puteți adăuga fișiere `.cpp`, `.h` și un folder `shaders/`).

## Etape

| Etapa | Săptămâna | Ce arătați (demo de 5 minute la laborator) |
| --- | --- | --- |
| 1 | S5 | Terenul sau scena, camera și modelele provizorii |
| 2 | S8 | Texturi, iluminare, modelele finale, coliziuni |
| 3 | S11 | Umbre, cer zi–noapte, apă, nori sau post-procesare, după temă |
| Final | săptămâna de suport | Prezentarea proiectului (10 minute), condusă de căpitan |

## Evaluare

| Criteriu | Din nota proiectului |
| --- | --- |
| Cerințele minime | 50% |
| Extensii (trei, câte una pentru fiecare membru) | 25% |
| Calitate: cel puțin 30 FPS în laborator, fără erori OpenGL, cod organizat pe engine | 10% |
| Prezentare și înțelegere: fiecare membru își explică partea și codul ales de profesor | 15% |

Regulile comune (echipe, fork, AI, licențe) sunt în [projects/README.md](../README.md).
