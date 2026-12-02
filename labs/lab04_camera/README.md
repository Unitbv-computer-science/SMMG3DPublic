# Laborator 4 – Camera interactivă

**Scop:** o cameră „first person” controlată de la tastatură și mouse și o cameră care se rotește automat
în jurul scenei.

**Curs asociat:** Săptămâna 4 – Camera: matricea de vizualizare, unghiuri Euler, proiecții.

**Cod de bază:** `starter/main.cpp` desenează 9 cuburi colorate. Clasa `smmg::Camera` din engine
calculează matricile de vizualizare și proiecție și axele camerei. Voi scrieți clasa
`MyCameraController`, care mută și rotește camera.

## Cerințe (10 puncte)

1. **Deplasarea (3 p).** **W/S** înainte și înapoi pe direcția privirii, **A/D** stânga și dreapta, **Q/E**
   jos și sus. Viteza nu depinde de numărul de cadre pe secundă (`deltaTime`); cu **Shift** camera merge
   de 4 ori mai repede.
2. **Resetarea (1 p).** Tasta **R** readuce camera la poziția, orientarea și FOV-ul inițial.
3. **Rotirea cu mouse-ul (2 p).** Cât timp butonul drept este apăsat, mișcarea mouse-ului rotește camera
   (yaw pe orizontală, pitch pe verticală). Pitch-ul rămâne între −89° și 89°.
4. **Zoom (1 p).** Rotița mouse-ului modifică FOV-ul, între 10° și 90°.
5. **Orbita (2 p).** Tasta **O** pornește o cameră care se rotește automat în jurul cubului din centru,
   privind mereu spre el. Raza, înălțimea și viteza se aleg din ImGui.
6. **Proiecția (1 p).** Tasta **P** comută între proiecția perspectivă și cea ortografică.

## Bonus

- Camera merge pe o **curbă Catmull-Rom** printre cuburi, cu puncte de control alese de voi, și privește
  în direcția de mers (tangenta curbei).
- Rotire tip „arcball” cu butonul stâng: camera se rotește în jurul obiectului, nu în jurul ei.

## Indicații

- `deltaTime` este timpul, în secunde, de la cadrul anterior. Distanța parcursă = viteză × `deltaTime`.
- `input.IsKeyDown` este adevărat cât timp tasta este ținută apăsată; `input.WasKeyPressed` doar în cadrul
  în care a fost apăsată (potrivit pentru comutatoare ca R, O, P).
- Pe ecran axa y crește în jos, deci mouse-ul împins în sus are `MouseDelta().y < 0`.
- `camera.Rotate(yaw, pitch)` adaugă unghiurile și limitează singur pitch-ul.
