# Laborator 1 – Primul triunghi cu shadere

**Scop:** desenarea primelor primitive cu pipeline-ul programabil OpenGL: VBO, VAO, atribute de vârf,
vertex shader și fragment shader.

**Curs asociat:** Săptămâna 1 – Pipeline-ul grafic modern.

**Cod de bază:** `starter/main.cpp` desenează un triunghi alb. Shaderele sunt în `starter/shaders`.
După o modificare în shadere apăsați **F5** în aplicație; nu e nevoie de recompilare.

## Pregătire

1. Instalați Visual Studio 2022 (cu „Desktop development with C++”) și Git.
2. Clonați repository-ul [SMMG3DPublic](https://github.com/Unitbv-computer-science/SMMG3DPublic) și deschideți folderul în Visual Studio, ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
3. Creați-vă o ramură proprie de lucru (`git switch -c lucru`).
4. În Visual Studio alegeți ținta **`lab01_triangle.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
5. Lucrați în `labs/lab01_triangle/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Pipeline-ul grafic.** Placa video primește o listă de vârfuri și le transformă în pixeli în câteva
etape. Două dintre ele le scriem noi, ca programe mici în limbajul GLSL:

- **vertex shader-ul** rulează o dată pentru fiecare vârf și calculează poziția lui pe ecran
  (`gl_Position`), în coordonate normalizate: x și y între −1 și 1, cu originea în centrul ferestrei;
- **fragment shader-ul** rulează o dată pentru fiecare pixel acoperit de primitivă și îi dă culoarea.

Între ele, rasterizatorul împarte primitiva în fragmente și **interpolează** valorile de ieșire ale
vârfurilor (de exemplu culoarea). De aceea un triunghi cu vârfuri roșu, verde și albastru are culorile
amestecate lin în interior.

**Datele vârfurilor** stau în memoria plăcii video, într-un *Vertex Buffer Object* (VBO). Un *Vertex
Array Object* (VAO) descrie cum se citesc: ce atribut se află la ce locație (`layout(location = 0)` în
shader), câte componente are și la ce distanță (*stride*) se găsește următorul vârf.

**Primitivele** se aleg la desenare: `GL_POINTS` desenează fiecare vârf ca un punct, `GL_TRIANGLES`
grupează vârfurile câte trei. Același buffer poate fi desenat în moduri diferite.

Față de vechiul OpenGL cu *pipeline* fix (`glBegin`/`glEnd`), modul modern mută aproape toată munca în
shadere. Același model se regăsește în Vulkan și DirectX 12.

## Rezultatul așteptat

![Laborator 1 – Primul triunghi cu shadere – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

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

## Resurse

- [Learn OpenGL – Hello Triangle](https://learnopengl.com/Getting-started/Hello-Triangle)
- [Learn OpenGL – Shaders](https://learnopengl.com/Getting-started/Shaders)
- [docs.gl – glVertexAttribPointer](https://docs.gl/gl4/glVertexAttribPointer)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
