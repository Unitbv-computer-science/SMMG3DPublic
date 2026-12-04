# Laborator 3 – Proiecții, indexarea primitivelor, cub, wireframe

**Scop:** desenarea cu index buffer, matricile model–view–projection, diferența dintre proiecția
ortografică și cea perspectivă, zoom prin câmpul vizual și modul wireframe.

**Curs asociat:** Săptămâna 3 – Primitive, indexare și transformarea MVP.

**Cod de bază:** `starter/main.cpp` are vârfurile și indicii piramidei, shaderul MVP și fereastra ImGui.
Matricile model și view sunt deja calculate; proiecția și desenarea lipsesc.

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab03_projections.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab03_projections/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Primitive indexate.** Un cub are 8 colțuri, dar 12 triunghiuri înseamnă 36 de vârfuri. În loc să
repetăm aceleași coordonate, punem cele 8 vârfuri într-un VBO și descriem triunghiurile printr-o listă de
**indici** într-un *Element Buffer Object* (EBO). Desenarea se face cu `glDrawElements`, care citește
indicii și ia vârfurile corespunzătoare.

**Spațiile de coordonate.** Un vârf trece prin mai multe spații: *model* (coordonatele obiectului),
*lume* (după matricea model), *cameră* (după matricea de vizualizare) și *clip* (după matricea de
proiecție). Apoi placa video împarte la w și obține coordonatele normalizate de dispozitiv.

**Proiecția ortografică** păstrează paralelismul și dimensiunile: obiectele nu se micșorează cu
distanța. Se definește printr-un paralelipiped (stânga, dreapta, jos, sus, aproape, departe). Este
folosită în CAD, în hărți și pentru umbre de la lumini direcționale.

**Proiecția perspectivă** imită ochiul: obiectele îndepărtate sunt mai mici. Se definește prin unghiul
de vizualizare vertical (*field of view*), raportul lățime / înălțime al ferestrei și planurile apropiat
și îndepărtat. Un FOV mai mic dă efectul de zoom.

**Moduri de desenare.** `glPolygonMode` alege dacă poligoanele se umplu (`GL_FILL`) sau se desenează doar
muchiile (`GL_LINE`, *wireframe*). **Testul de adâncime** (`GL_DEPTH_TEST`) păstrează pentru fiecare
pixel fragmentul cel mai apropiat, ca fețele din spate să nu le acopere pe cele din față.

## Rezultatul așteptat

![Laborator 3 – Proiecții, indexarea primitivelor, cub, wireframe – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

## Cerințe (10 puncte)

1. **Index buffer (2 p).** Completați `CreateIndexed` (VAO, VBO, EBO și atributele) și desenați piramida
   cu `glDrawElements`. Piramida are 5 vârfuri și 6 triunghiuri.
2. **Wireframe (1 p).** Tasta **W** afișează piramida din linii, tasta **S** revine la desenul solid
   (`glPolygonMode`).
3. **Proiecția (3 p).** Funcția `ProjectionMatrix(bool orthographic)` întoarce proiecția ortografică
   (`glm::ortho`) sau perspectivă (`glm::perspective`). Tasta **P** comută între ele. Observați că în
   proiecția ortografică fețele paralele rămân paralele.
4. **Zoom (2 p).** Tastele **I** și **D** cresc și scad câmpul vizual (FOV) al proiecției perspective,
   între 10 și 120 de grade.
5. **Cubul (2 p).** Înlocuiți piramida cu un cub din 8 vârfuri și 12 triunghiuri (36 de indici), fiecare
   colț cu altă culoare.

## Bonus

- **Simbolul Mercedes** desenat cu un **geometry shader**: un singur punct la intrare, la ieșire un cerc
  și trei raze, cu grosime și culoare date prin variabile uniforme. `smmg::gl::Shader` primește calea
  geometry shader-ului ca al treilea parametru.
- Cubul cu fețe de culori uniforme. De ce nu mai ajung 8 vârfuri?

## Indicații

- EBO-ul se leagă (`glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, …)`) **cât timp VAO-ul este legat**; altfel
  VAO-ul nu îl reține.
- `glDrawElements(GL_TRIANGLES, numărIndici, GL_UNSIGNED_INT, nullptr)`.
- Cu `glm::ortho`, lățimea volumului trebuie să fie înălțimea × `AspectRatio()`, altfel cubul pare turtit.
- Planul apropiat (`near`) al proiecției perspective trebuie să fie mai mare decât 0.

## Resurse

- [Learn OpenGL – Coordinate Systems](https://learnopengl.com/Getting-started/Coordinate-Systems)
- [Song Ho Ahn – OpenGL Projection Matrix](https://www.songho.ca/opengl/gl_projectionmatrix.html)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
