# Laborator 7 – Modele 3D, graf de scenă, normal mapping

**Scop:** încărcarea modelelor 3D cu materialele lor, o scenă ierarhică (piese care se mișcă împreună cu
obiectul de care sunt prinse), un obiect controlat de utilizator cu coliziuni simple și detalii de
suprafață cu o hartă de normale.

**Curs asociat:** Săptămâna 7 – Modele, graf de scenă, normal mapping.

**Cod de bază:** `starter/main.cpp` încarcă modelele OBJ din `resources/models` cu `smmg::Model`
(Assimp): un elicopter din trei piese (corp, rotor, rotor de coadă) și un tanc din două (șasiu, turelă).
Fiecare piesă are originea în punctul ei de rotație. Podeaua și zidul de cărămidă sunt mesh-uri generate.
Clasa `SceneNode` din `SceneNode.h` este nodul grafului de scenă.

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab07_models.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab07_models/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Modele 3D din fișiere.** Formatele uzuale sunt OBJ (cu materialele în fișierul MTL), FBX și glTF 2.0.
Biblioteca **Assimp** le citește pe toate și le aduce la aceeași structură: o scenă cu mesh-uri,
materiale și o ierarhie de noduri. La import cerem triangularea poligoanelor, generarea normalelor și a
tangentelor. Clasa `smmg::Model` din engine face acest lucru și încarcă texturile din materiale.

**Graful de scenă.** Obiectele compuse se organizează într-un arbore: elicopterul are copii rotorul
principal și rotorul de coadă, tancul are copil turela. Fiecare nod are o transformare **locală**,
relativă la părinte. Transformarea în lume a unui nod este transformarea în lume a părintelui înmulțită
cu transformarea lui locală. Mutăm părintele și copiii vin după el; rotim doar rotorul și restul rămâne
pe loc.

**Coliziuni simple.** Fiecare obiect primește un volum simplu: un cerc (sau o sferă) ori un dreptunghi
aliniat cu axele. Două cercuri se ciocnesc dacă distanța dintre centre este mai mică decât suma
razelor. Un cerc și un dreptunghi se ciocnesc dacă punctul din dreptunghi cel mai apropiat de centrul
cercului este la o distanță mai mică decât raza. Dacă o mutare produce coliziune, o anulăm.

**Normal mapping.** Un zid plat poate părea în relief dacă schimbăm normala în fiecare fragment. Normalele
perturbate se citesc dintr-o textură, *harta de normale*, exprimate față de suprafață, în **spațiul
tangent**. Matricea TBN (tangentă, bitangentă, normală) le duce în spațiul lumii, unde se calculează
iluminarea obișnuită. Harta de normale se încarcă **liniar**, nu sRGB.

## Rezultatul așteptat

![Laborator 7 – Modele 3D, graf de scenă, normal mapping – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

## Cerințe (10 puncte)

1. **Materialele modelelor (2 p).** În `model.frag` culoarea vine din material (textura difuză sau
   culoarea `Kd` din fișierul `.mtl`), plus componenta speculară Blinn-Phong cu `shininess` din material.
2. **Graful de scenă (2 p).** `SceneNode::WorldMatrix` și `SceneNode::Draw` compun transformarea fiecărui
   nod cu a părintelui și desenează recursiv copiii. Rotoarele sunt copiii elicopterului, turela este
   copilul tancului.
3. **Elicopterul (2 p).** Rotoarele se învârt (cel principal în jurul axei OY, cel de coadă în jurul axei OX
   a corpului). Elicopterul zboară în cerc, cu botul pe direcția de mers, ușor înclinat spre interior.
4. **Tancul (2 p).** Săgețile conduc tancul (înainte, înapoi, rotire), tastele **Z** și **X** rotesc
   turela. Tancul nu poate trece prin celălalt tanc și nici prin zid (coliziune cerc–cerc și cerc–dreptunghi
   în planul XZ).
5. **Normal mapping (2 p).** Zidul folosește harta `bricks_normal.png`: baza tangentă (TBN) în vertex shader,
   normala din hartă în fragment shader. Bifa din ImGui compară zidul cu și fără hartă de normale.

## Bonus

- O cameră care urmărește tancul din spate (o cameră atașată unui nod din graful de scenă).
- Tunul trage proiectile care cad sub gravitație și dispar când lovesc solul sau zidul.
- Un model descărcat (glTF, cu texturi), de exemplu de pe Sketchfab sau din glTF-Sample-Models.

## Indicații

- Transformarea copilului se scrie în coordonatele părintelui. Matricea lumii a copilului este
  `M_lume(părinte) · M_locală(copil)`.
- Ordinea contează: `heading * bank` înclină elicopterul în jurul axei lui, nu în jurul axei lumii.
- Botul elicopterului și fața tancului sunt spre −Z în modele.
- Harta de normale stochează vectori, nu culori: se încarcă liniar (fără sRGB), iar valoarea se transformă
  cu `n = 2·c − 1`.
- Modelele se regenerează cu `python tools/generate_models.py`.

## Resurse

- [Learn OpenGL – Model Loading](https://learnopengl.com/Model-Loading/Assimp)
- [Learn OpenGL – Normal Mapping](https://learnopengl.com/Advanced-Lighting/Normal-Mapping)
- [Modele glTF de test (Khronos)](https://github.com/KhronosGroup/glTF-Sample-Assets)
- [Learn OpenGL – Collision detection (2D)](https://learnopengl.com/In-Practice/2D-Game/Collisions/Collision-detection)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
