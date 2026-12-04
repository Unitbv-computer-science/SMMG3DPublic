# Laborator 12 – Apă

**Scop:** o suprafață de apă animată, cu valuri calculate în vertex shader, care reflectă și refractă
scena. Reflexia și refracția se randează în framebuffer-e și se aplică prin texturare proiectivă.

**Curs asociat:** Săptămâna 12 – Simularea apei și teme avansate.

**Cod de bază:** `starter/main.cpp` desenează o insulă (relieful din laboratorul 11) și cerul.
Fereastra ImGui are deja controalele pentru valuri, hărți și Fresnel. De completat: `starter/main.cpp`,
`starter/shaders/water.vert`, `starter/shaders/water.frag` și `starter/shaders/terrain.vert`.
Hărțile apei sunt în `resources/textures/water` (`dudv.png`, `normal.png`).

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab12_water.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab12_water/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Suprafața apei** este o grilă plată deformată în vertex shader. Grila urmează camera în pași întregi
de o celulă, deci apa pare infinită, iar valurile se calculează din poziția în lume.

**Valuri.** O sumă de sinusoide face punctele să urce și să coboare, cu creste rotunde. La **valurile
Gerstner** punctele se mișcă pe cercuri: crestele se ascut, văile se lărgesc, ca la valurile reale.
Fiecare val are o direcție, o lungime de undă și o abruptețe; viteza vine din relația de dispersie a
valurilor de adâncime, `c = sqrt(g / k)`, cu `k = 2π / λ`. Normalele se calculează analitic, din
derivatele funcției de val.

**Reflexia** este scena văzută dintr-o cameră oglindită față de planul apei (înălțimea și unghiul
*pitch* își schimbă semnul). Se desenează într-un framebuffer separat doar ce este **deasupra** apei,
tăind restul cu un plan de tăiere (`gl_ClipDistance`).

**Refracția** este scena văzută de camera normală, dar doar ce este **sub** apă, tot într-un framebuffer
separat, împreună cu adâncimea.

**Texturare proiectivă.** Fiecare fragment al apei citește din cele două imagini pixelul aflat exact
în spatele lui, cu coordonate calculate din poziția lui pe ecran. O hartă **DuDv** deplasează puțin
aceste coordonate, iar o hartă de normale animată adaugă valuri mici pentru reflexia soarelui.

**Fresnel și turbiditate.** Privind de sus vedem fundul, privind razant vedem cerul reflectat
(aproximarea Schlick, cu F0 ≈ 0,02 pentru apă). Grosimea apei, aflată din diferența dintre adâncimea
fundului și cea a suprafeței, face apa adâncă mai tulbure și mai colorată decât cea de lângă mal.

## Rezultatul așteptat

![Laborator 12 – Apă – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

## Cerințe (10 puncte)

1. **Planul apei (1 p).** O grilă densă (`smmg::geometry::Grid`) la nivelul `waterLevel`, colorată
   uniform. Grila se mută cu camera (`uGridOffset`), deci apa pare infinită.
2. **Valuri (3 p).** În `water.vert`, cu cele 4 valuri din `uWaves`:
   - **sinusoide (1 p):** se modifică doar înălțimea, iar normala vine din derivate;
   - **Gerstner (2 p):** punctele se mișcă pe cercuri, crestele se ascut. Normala vine din tangentă și
     binormală.

   Modul (plan, sinusoide, Gerstner) se alege din ImGui. Viteza fiecărui val respectă relația de dispersie
   pentru apă adâncă, `c = sqrt(g / k)`.
3. **Lumina (1 p).** Strălucirea soarelui pe valuri (Blinn-Phong cu exponent mare).
4. **Reflexie și refracție (3 p).**
   - două framebuffer-e la jumătate din rezoluție;
   - reflexia se randează cu camera oglindită față de apă, refracția cu camera normală;
   - planuri de tăiere cu `gl_ClipDistance` și `GL_CLIP_DISTANCE0`: reflexia păstrează ce este deasupra
     apei, refracția ce este dedesubt;
   - în `water.frag` texturile se citesc cu **texturare proiectivă**, din coordonatele de ecran ale
     fragmentului.

   Imaginile din framebuffer-e apar în ImGui.
5. **DuDv, normale și Fresnel (2 p).** Harta DuDv, deplasată în timp, deformează coordonatele de
   textură. Harta de normale adaugă detalii mici. Reflexia și refracția se amestecă după Fresnel
   (Schlick, n = 1.33): privită de sus apa e transparentă, privită razant e oglindă.

## Bonus

- **Culoarea după adâncime:** citiți adâncimea din `refractionFbo->Depth()`, transformați-o în distanță
  (`uNear`, `uFar`) și faceți apa mai tulbure acolo unde fundul e departe de suprafață.
- **Spumă** pe creste (unde valul Gerstner urcă mult) și la țărm (unde adâncimea apei e mică).
- **Caustice** proiectate pe fundul apei.
- Mai multe valuri (8–16), generate aleator în jurul unei direcții a vântului.

## Indicații

- Ordinea în `OnRender`: reflexie → refracție → scena finală (teren, apă, cer).
- Camera oglindită: `smmg::Camera reflected = camera;` apoi `SetPosition` cu y = 2h − y și
  `Rotate(0, -2 * camera.Pitch())`.
- După randarea în framebuffer-e reveniți la fereastră cu
  `smmg::gl::Framebuffer::BindDefault(Width(), Height())`.
- Suma abrupteților valurilor Gerstner trebuie să rămână sub 1, altfel crestele formează bucle.
- Planul de tăiere puțin deplasat (de exemplu 0.3 m pentru reflexie, 1 m pentru refracție) ascunde
  marginile vizibile la țărm, unde valurile urcă peste nivelul apei.

## Resurse

- [GPU Gems, cap. 1 – Effective Water Simulation from Physical Models](https://developer.nvidia.com/gpugems/gpugems/part-i-natural-effects/chapter-1-effective-water-simulation-physical-models)
- [Catlike Coding – Waves (Gerstner)](https://catlikecoding.com/unity/tutorials/flow/waves/)
- [Exemplu: OpenGL Water](https://github.com/teodorplop/OpenGL-Water)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
