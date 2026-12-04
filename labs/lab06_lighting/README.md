# Laborator 6 – Lumina Blinn-Phong și tipuri de lumină

**Scop:** modelul de iluminare Phong și varianta Blinn-Phong, cu o lampă care se mișcă, atenuarea luminii
punctiforme și un reflector (lanternă).

**Curs asociat:** Săptămâna 6 – Iluminare: modelul Phong, Blinn-Phong, tipuri de lumină.

**Cod de bază:** `starter/main.cpp` desenează o podea, cuburi, sfere și lampa, și trimite deja în shader
toate variabilele uniforme (coeficienții, lampa, atenuarea, lanterna). Fereastra ImGui are controalele.
Shaderul `lit.frag` colorează deocamdată obiectele uniform, fără lumină.

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab06_lighting.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab06_lighting/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Modelul Phong** aproximează lumina reflectată de o suprafață ca sumă a trei componente:

- **ambientală**: o lumină slabă, aceeași peste tot, care simulează lumina reflectată de restul scenei
  (`ka · culoareLumină`);
- **difuză** (legea lui Lambert): proporțională cu cosinusul unghiului dintre normala suprafeței N și
  direcția spre lumină L, adică `kd · max(N · L, 0)`; nu depinde de poziția privitorului;
- **speculară**: pata strălucitoare care se mută când ne mișcăm. Phong compară direcția privirii V cu
  raza reflectată R: `ks · max(V · R, 0)^n`. **Blinn-Phong** folosește vectorul median `H = normalize(L + V)`
  și calculează `ks · max(N · H, 0)^n`; arată mai natural la unghiuri mari.

Exponentul n (*shininess*) controlează mărimea petei: valori mari dau suprafețe lucioase.

**Normalele** trebuie să rămână perpendiculare pe suprafață și după transformări. Pentru asta se
înmulțesc cu *matricea normalelor*, transpusa inversei matricii model, și se normalizează în fragment
shader după interpolare.

**Tipuri de lumină.**

- *direcțională* (soarele): doar o direcție, aceeași pentru toată scena;
- *punctiformă* (bec): o poziție, cu **atenuare** `1 / (Kc + Kl·d + Kq·d²)`, unde d este distanța;
- *reflector* (lanternă): poziție, direcție și un con. Intensitatea scade lin între unghiul interior și
  cel exterior, ca marginea luminii să nu fie tăiată brusc.

Contribuțiile mai multor lumini se adună.

## Rezultatul așteptat

![Laborator 6 – Lumina Blinn-Phong și tipuri de lumină – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

## Cerințe (10 puncte)

1. **Componenta ambientală (1 p).** `ka · culoareLumină · culoareObiect`, cu `ka` între 0 și 1.
2. **Componenta difuză (2 p).** Legea lui Lambert: `kd · max(N·L, 0)`. Normalele se transformă cu matricea
   normalelor (`uNormalMatrix`).
3. **Componenta speculară (2 p).** `ks · (R·V)^n` (Phong) și `ks · (N·H)^n` (Blinn-Phong), cu bifă în ImGui
   pentru comparație. Exponentul `n` se alege din ImGui.
4. **Lampa (1 p).** Lampa se rotește pe un cerc în planul XZ, cu raza, înălțimea și viteza alese din ImGui.
5. **Atenuarea (2 p).** Lumina lămpii scade cu distanța: `1 / (c + l·d + q·d²)`.
6. **Lanterna (2 p).** Un reflector care pleacă din cameră pe direcția privirii, pornit cu tasta **F**.
   Intensitatea scade lin între conul interior și cel exterior.

## Bonus

- Mai multe lumini punctiforme (un tablou de structuri `uniform PointLight uLights[4]`) și o lumină
  direcțională (soarele).
- Iluminare **Gouraud** (calculată în vertex shader) față de **Phong** (în fragment shader): comparați pe
  o sferă cu puține fețe.

## Indicații

- Toate vectorii din formule (N, L, V, R, H) trebuie normalizați.
- `reflect(I, N)` primește direcția **incidentă** (de la lumină spre suprafață), deci `reflect(-L, N)`.
- Speculara se adaugă doar unde fața este luminată (`N·L > 0`), altfel apar reflexii pe partea din umbră.
- Comparați cosinusuri, nu unghiuri: `dot(-L, direcțieReflector)` față de `cos(unghi)`.
- În documentul vechi coeficienții se modificau cu tastele A/Z, D/C, S/X. Aceste taste mișcă acum camera,
  deci coeficienții se modifică din ImGui.

## Resurse

- [Learn OpenGL – Basic Lighting](https://learnopengl.com/Lighting/Basic-Lighting)
- [Learn OpenGL – Light casters](https://learnopengl.com/Lighting/Light-casters)
- [Learn OpenGL – Advanced Lighting (Blinn-Phong)](https://learnopengl.com/Advanced-Lighting/Advanced-Lighting)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
