# Laborator 3 – Proiecții, indexarea primitivelor, cub, wireframe

**Scop:** desenarea cu index buffer, matricile model–view–projection, diferența dintre proiecția
ortografică și cea perspectivă, zoom prin câmpul vizual și modul wireframe.

**Curs asociat:** Săptămâna 3 – Primitive, indexare și transformarea MVP.

**Cod de bază:** `starter/main.cpp` are vârfurile și indicii piramidei, shaderul MVP și fereastra ImGui.
Matricile model și view sunt deja calculate; proiecția și desenarea lipsesc.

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
