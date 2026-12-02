# Laborator 12 – Apă

**Scop:** o suprafață de apă animată, cu valuri calculate în vertex shader, care reflectă și refractă
scena. Reflexia și refracția se randează în framebuffer-e și se aplică prin texturare proiectivă.

**Curs asociat:** Săptămâna 12 – Simularea apei și teme avansate.

**Cod de bază:** `starter/main.cpp` desenează o insulă (relieful din laboratorul 11) și cerul.
Fereastra ImGui are deja controalele pentru valuri, hărți și Fresnel. De completat: `starter/main.cpp`,
`starter/shaders/water.vert`, `starter/shaders/water.frag` și `starter/shaders/terrain.vert`.
Hărțile apei sunt în `resources/textures/water` (`dudv.png`, `normal.png`).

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
