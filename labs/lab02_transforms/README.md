# Laborator 2 – Transformări cu variabile uniforme

**Scop:** mișcarea unui obiect cu matrici de transformare (translație, rotație, scalare) trimise
din aplicație în vertex shader ca variabile uniforme.

**Curs asociat:** Săptămâna 2 – Matematică pentru grafică: vectori, matrici, transformări.

**Cod de bază:** `starter/main.cpp` desenează triunghiul RGB din laboratorul 1, nemișcat. Fereastra
ImGui are deja butoanele pentru fiecare mod; funcția `ModelMatrix()` întoarce deocamdată matricea
identitate. Variabila `t` crește cu timpul (secunde × viteză).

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
