# Laborator 2 – Transformări cu variabile uniforme

**Scop:** mișcarea unui obiect cu matrici de transformare (translație, rotație, scalare) trimise
din aplicație în vertex shader ca variabile uniforme.

**Curs asociat:** Săptămâna 2 – Matematică pentru grafică: vectori, matrici, transformări.

**Cod de bază:** `starter/main.cpp` desenează triunghiul RGB din laboratorul 1, nemișcat. Fereastra
ImGui are deja butoanele pentru fiecare mod; funcția `ModelMatrix()` întoarce deocamdată matricea
identitate. Variabila `t` crește cu timpul (secunde × viteză).

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab02_transforms.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab02_transforms/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Transformări afine în coordonate omogene.** Translația, rotația și scalarea se scriu toate ca matrici
4 × 4, dacă punctul are a patra componentă w = 1. Avantajul: mai multe transformări se compun
**înmulțind matricile**, iar rezultatul se aplică vârfului printr-o singură înmulțire.

- translația cu (tx, ty, tz) pune valorile pe ultima coloană a matricii;
- scalarea cu (sx, sy, sz) pune factorii pe diagonală;
- rotația în jurul axei OZ cu unghiul θ folosește cos θ și sin θ în colțul din stânga sus.

**Ordinea contează.** Înmulțirea matricilor nu este comutativă: „întâi rotesc, apoi mut” (`T · R`) dă
altceva decât „întâi mut, apoi rotesc” (`R · T`). Transformarea scrisă cel mai la dreapta se aplică
prima. Pentru a roti sau scala un obiect în jurul propriului centru `C`, îl aducem întâi în origine,
aplicăm transformarea și îl ducem înapoi: `T(C) · R · T(−C)`.

**Variabilele uniforme** sunt valori trimise din aplicație către shader, aceleași pentru toate vârfurile
unui apel de desenare. Shader-ul declară `uniform mat4 uModel`; aplicația îi află locația o singură dată
și îi trimite valoarea nouă la fiecare cadru. Așa animăm obiectul fără să modificăm bufferul de vârfuri.

**Mișcarea în timp** se obține din timpul scurs: o translație `A · sin(t)` merge stânga-dreapta, iar
(`r · cos t`, `r · sin t`) descrie un cerc.

## Rezultatul așteptat

![Laborator 2 – Transformări cu variabile uniforme – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

## Cerințe (10 puncte)

1. **Variabila uniformă (2 p).** Declarați `uniform mat4 uModel` în `transform.vert` și înmulțiți
   poziția cu ea. În aplicație cereți locația cu `glGetUniformLocation` (o singură dată, în `OnInit`) și
   trimiteți matricea la fiecare cadru cu `glUniformMatrix4fv`.
2. **Translație pe OX (1 p).** Triunghiul merge de la stânga la dreapta și înapoi.
3. **Translație pe OY (1 p).** Triunghiul merge de jos în sus și înapoi.
4. **Cerc (2 p).** Centrul de greutate al triunghiului se mișcă pe un cerc, în sensul acelor de
   ceasornic sau invers, după bifa din ImGui.
5. **Rotație în jurul axei OZ (2 p).** Triunghiul se rotește în jurul propriului centru de greutate,
   nu în jurul originii.
6. **Scalare (2 p).** Triunghiul crește și scade pe OX și OY, tot față de centrul de greutate.
   Raportul dintre scalarea pe Y și pe X se alege din ImGui.

## Bonus

- Modul „cerc + rotație”: triunghiul se rotește în jurul lui însuși în timp ce merge pe cerc.
  Explicați de ce `T · R` și `R · T` dau mișcări diferite.
- Corectați deformarea cauzată de fereastra dreptunghiulară: triunghiul trebuie să rămână echilateral
  și cercul să fie cerc (indiciu: o matrice de scalare cu `1 / AspectRatio()` pe X).

## Indicații

- `glm::translate(m, v)`, `glm::rotate(m, unghi, axă)` și `glm::scale(m, v)` înmulțesc `m` **la dreapta**
  cu transformarea nouă. Ultima transformare scrisă este prima aplicată vârfului.
- Rotația în jurul unui punct `C`: `T(C) · R · T(−C)`.
- `glm::rotate` primește unghiul în **radiani** (`glm::radians(grade)`).
- `GL_FALSE` la `glUniformMatrix4fv`: GLM stochează matricile pe coloane, exact ca OpenGL.

## Resurse

- [Learn OpenGL – Transformations](https://learnopengl.com/Getting-started/Transformations)
- [GLM – manual](https://github.com/g-truc/glm/blob/master/manual.md)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
