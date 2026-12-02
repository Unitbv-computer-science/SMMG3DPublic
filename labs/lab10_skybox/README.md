# Laborator 10 – Skybox și maparea mediului

**Scop:** texturi cubice (cubemap), un cer care înconjoară scena și obiecte care reflectă și refractă
mediul: apă, sticlă, diamant.

**Curs asociat:** Săptămâna 10 – Maparea mediului și skybox.

**Cod de bază:** `starter/main.cpp` desenează o sferă și un cub cu o lumină difuză simplă, pe fundal gri.
Fereastra ImGui are deja butoanele pentru efect, material și zi/noapte. Shaderele sunt în
`starter/shaders`; după o modificare apăsați **F5**.

Imaginile cerului sunt în `resources/textures/skybox` (zi) și `resources/textures/skybox_night` (noapte).

## Cerințe (10 puncte)

1. **Textura cubică (2 p).** Completați `LoadCubemap`: șase imagini (`right`, `left`, `top`, `bottom`,
   `front`, `back`) încărcate cu `smmg::gl::ReadImage` și `glTexImage2D` pe
   `GL_TEXTURE_CUBE_MAP_POSITIVE_X + i`. Folosiți filtrare liniară și `GL_CLAMP_TO_EDGE` pe S, T și R.
2. **Skybox (2 p).** Desenați cubul `skyCube` cu `skybox.vert`/`skybox.frag`:
   - matricea de vizualizare fără translație, ca cerul să nu se apropie niciodată;
   - adâncimea 1.0 în vertex shader (`gl_Position = clip.xyww`);
   - skybox-ul se desenează **ultimul**, cu `glDepthFunc(GL_LEQUAL)`.
3. **Reflexie (2 p).** În `environment.frag` obiectele reflectă cerul pe direcția `reflect(I, N)`.
4. **Refracție (2 p).** Direcția `refract(I, N, 1.0 / n)`, cu `n` ales din ImGui: apă 1.33, sticlă 1.52,
   diamant 2.42.
5. **Fresnel (1 p).** Amestecați reflexia și refracția cu aproximarea Schlick:
   `F0 = ((n − 1) / (n + 1))²`, `F = F0 + (1 − F0)(1 − cos θ)⁵`. Marginile sferei devin oglindă, centrul
   rămâne transparent.
6. **Zi și noapte (1 p).** Încărcați și cerul de noapte. Sliderul „Noapte” amestecă cele două ceruri, atât
   în skybox, cât și în reflexii (`mix(zi, noapte, uNightFactor)`).

Efectul (reflexie, refracție, Fresnel) și materialul se aleg din fereastra ImGui.

## Bonus

- **Aberație cromatică:** refractați separat canalele R, G și B cu indici ușor diferiți
  (de exemplu n, n + 0.02, n + 0.04).
- **Cubemap dinamic:** randați scena în cele 6 fețe ale unui cubemap dintr-un framebuffer, din centrul
  sferei, ca sfera să reflecte și cubul care se rotește.
- Un model încărcat cu `smmg::Model` (de exemplu un ceainic) cu material de tip sticlă.

## Indicații

- Fețele unui cubemap **nu** se întorc pe verticală la încărcare (`flipVertically = false`).
- `I` este direcția de la cameră spre fragment, `I = normalize(pozițieLume − uCameraPos)`.
- Normalele se transformă cu `uNormalMatrix` (inversa transpusei matricei model), altfel reflexia pe cubul
  care se rotește este greșită.
- Dacă vedeți linii la marginile dintre fețele cerului, lipsește `GL_CLAMP_TO_EDGE` pe una din axe.
- Dacă skybox-ul acoperă obiectele, verificați `clip.xyww` și `GL_LEQUAL`.
