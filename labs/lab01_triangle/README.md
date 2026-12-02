# Laborator 1 – Primul triunghi cu shadere

**Scop:** desenarea primelor primitive cu pipeline-ul programabil OpenGL: VBO, VAO, atribute de vârf,
vertex shader și fragment shader.

**Curs asociat:** Săptămâna 1 – Pipeline-ul grafic modern.

**Cod de bază:** `starter/main.cpp` desenează un triunghi alb. Shaderele sunt în `starter/shaders`.
După o modificare în shadere apăsați **F5** în aplicație; nu e nevoie de recompilare.

## Cerințe (10 puncte)

1. **Triunghi colorat (3 p).** Adăugați culoarea în structura `ColoredVertex`, descrieți atributul 1
   cu `glVertexAttribPointer` și transmiteți culoarea din vertex shader în fragment shader.
   Vârfurile sunt roșu, verde și albastru, iar culoarea se interpolează pe suprafață.
2. **Culoarea fundalului (1 p).** Adăugați în fereastra ImGui un `ImGui::ColorEdit3` care modifică
   `clearColor`.
3. **Puncte coliniare (2 p).** Pe fundal roșu, desenați trei puncte verzi coliniare cu `GL_POINTS`.
   Dimensiunea punctelor vine dintr-o variabilă uniformă `uPointSize` și se setează în vertex shader
   prin `gl_PointSize` (activați `GL_PROGRAM_POINT_SIZE`).
4. **X din 5 puncte (2 p).** Pe fundal albastru, desenați un „X” format din 5 puncte verzi.
5. **Clepsidra (2 p).** Pe fundal portocaliu, desenați o clepsidră din două triunghiuri care se ating
   în centrul ecranului.

Scena (triunghi, puncte coliniare, X, clepsidră) se alege din fereastra ImGui cu `ImGui::RadioButton`.

## Bonus

- Un pătrat format din două triunghiuri desenat cu un **index buffer** (`GL_ELEMENT_ARRAY_BUFFER` și
  `glDrawElements`), care pregătește laboratorul 3.
- Simbolul Google Play din triunghiuri colorate.

## Indicații

- Ordinea pașilor: `glGenVertexArrays` → `glBindVertexArray` → `glGenBuffers` → `glBindBuffer` →
  `glBufferData` → `glEnableVertexAttribArray` + `glVertexAttribPointer` pentru fiecare atribut.
- `stride` este `sizeof(ColoredVertex)`, iar `offset` este `offsetof(ColoredVertex, câmp)`.
- În coordonatele normalizate (NDC) ecranul este de la −1 la 1 pe X și pe Y.
- Erorile de compilare ale shaderelor apar în consolă, cu fișierul și linia.
