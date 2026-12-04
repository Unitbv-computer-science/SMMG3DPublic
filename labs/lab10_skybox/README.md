# Laborator 10 – Skybox și maparea mediului

**Scop:** texturi cubice (cubemap), un cer care înconjoară scena și obiecte care reflectă și refractă
mediul: apă, sticlă, diamant.

**Curs asociat:** Săptămâna 10 – Maparea mediului și skybox.

**Cod de bază:** `starter/main.cpp` desenează o sferă și un cub cu o lumină difuză simplă, pe fundal gri.
Fereastra ImGui are deja butoanele pentru efect, material și zi/noapte. Shaderele sunt în
`starter/shaders`; după o modificare apăsați **F5**.

Imaginile cerului sunt în `resources/textures/skybox` (zi) și `resources/textures/skybox_night` (noapte).

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab10_skybox.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab10_skybox/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Cubemap.** O textură formată din șase imagini pătrate, câte una pentru fiecare față a unui cub (+X,
−X, +Y, −Y, +Z, −Z). Nu se citește cu coordonate (u, v), ci cu o **direcție** 3D: placa video alege fața
și punctul în care direcția iese din cub.

**Skybox.** Cerul este un cub mare desenat în jurul camerei, cu cubemap-ul pe interior. Pentru ca
cerul să pară infinit:

- din matricea de vizualizare păstrăm doar rotația, deci cubul se mișcă odată cu camera;
- în vertex shader forțăm adâncimea maximă, iar testul de adâncime se setează la „mai mic sau egal”;
- skybox-ul se desenează ultimul, ca fragmentele acoperite de scenă să nu mai fie calculate.

**Reflexie.** Pe un obiect lucios, direcția de vedere se reflectă față de normală (`reflect`), iar
culoarea se citește din cubemap pe direcția reflectată. Obiectul pare o oglindă care arată cerul.

**Refracție.** Lumina se frânge la trecerea dintr-un mediu în altul, după legea lui Snell. Funcția
`refract` primește raportul indicilor de refracție: aer → apă 1/1,33, aer → sticlă 1/1,52,
aer → diamant 1/2,42.

**Efectul Fresnel.** Cât din lumină se reflectă depinde de unghi: privind perpendicular vedem prin
suprafață, privind razant vedem o oglindă. Aproximarea Schlick, `F = F0 + (1 − F0)(1 − cos θ)^5`,
amestecă reflexia și refracția. Amestecând două cubemap-uri obținem tranziția zi / noapte.

## Rezultatul așteptat

![Laborator 10 – Skybox și maparea mediului – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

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

## Resurse

- [Learn OpenGL – Cubemaps](https://learnopengl.com/Advanced-OpenGL/Cubemaps)
- [OpenGL sky (cer procedural)](https://github.com/shff/opengl_sky)
- [Atmosphere (împrăștierea atmosferică)](https://github.com/danielshervheim/atmosphere)
- [Cubemap-uri gratuite: Humus](https://www.humus.name/index.php?page=Textures)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
