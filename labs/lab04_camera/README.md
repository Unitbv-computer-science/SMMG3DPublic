# Laborator 4 – Camera interactivă

**Scop:** o cameră „first person” controlată de la tastatură și mouse și o cameră care se rotește automat
în jurul scenei.

**Curs asociat:** Săptămâna 4 – Camera: matricea de vizualizare, unghiuri Euler, proiecții.

**Cod de bază:** `starter/main.cpp` desenează 9 cuburi colorate. Clasa `smmg::Camera` din engine
calculează matricile de vizualizare și proiecție și axele camerei. Voi scrieți clasa
`MyCameraController`, care mută și rotește camera.

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab04_camera.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab04_camera/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Camera ca matrice de vizualizare.** OpenGL nu are o cameră: mutăm toată lumea în sens invers. Matricea
de vizualizare se construiește cu `lookAt` din poziția camerei, punctul privit și direcția „sus”.

**Unghiuri Euler.** Orientarea camerei se descrie prin *yaw* (rotație stânga-dreapta, în jurul axei Y)
și *pitch* (sus-jos). Din ele se calculează vectorul **înainte**; vectorul **dreapta** este produsul
vectorial dintre înainte și axa Y a lumii, iar vectorul **sus** al camerei vine din dreapta × înainte.
*Pitch*-ul se limitează la ±89°, altfel înainte devine paralel cu axa Y și produsul vectorial dispare
(*gimbal lock*). Quaternionii evită această problemă și sunt folosiți pentru rotații libere.

**Mișcarea independentă de cadre.** Pentru ca viteza camerei să nu depindă de calculator, deplasarea pe
un cadru este `viteză × deltaTime`, unde `deltaTime` este timpul scurs de la cadrul anterior.

**Camera FPS și camera orbită.** Camera FPS se mișcă liber (W A S D, Q E) și se rotește cu mouse-ul.
Camera orbită privește mereu același punct și se deplasează pe o sferă în jurul lui, cu poziția dată de
rază, azimut și elevație (coordonate sferice).

**Zoom-ul** se face micșorând unghiul de vizualizare al proiecției perspective, nu mutând camera.

## Rezultatul așteptat

![Laborator 4 – Camera interactivă – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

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

## Resurse

- [Learn OpenGL – Camera](https://learnopengl.com/Getting-started/Camera)
- [Euler angles vs. quaternions (3D Game Engine Programming)](https://www.3dgep.com/understanding-quaternions/)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
