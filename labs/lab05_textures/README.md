# Laborator 5 – Texturi și amestec

**Scop:** aplicarea texturilor pe obiecte: coordonate de textură, unități de textură, amestecul a două
texturi, texturarea fețelor unui obiect și diferența dintre texturile liniare și cele sRGB.

**Curs asociat:** Săptămâna 5 – Texturi: coordonate, filtrare, mipmap-uri, sRGB.

**Cod de bază:** `starter/main.cpp` desenează un dreptunghi și (după cerința 4) o piramidă și un cub,
colorate după normală. Texturile sunt în `resources/textures` (`bricks.png`, `stones.png`).

## Cerințe (10 puncte)

1. **Primul obiect texturat (2 p).** Coordonatele de textură ale dreptunghiului, încărcarea texturii
   `bricks.png` cu `smmg::gl::Texture2D` și citirea ei în fragment shader.
2. **Amestecul a două texturi (2 p).** A doua textură (`stones.png`) pe unitatea 1, amestecată cu
   `mix(…, …, uMix)`. Tastele **I** și **O** cresc și scad factorul de amestec, între 0 și 1.
3. **Culoarea vârfurilor (1 p).** Culoarea texturii se înmulțește cu culoarea interpolată a vârfurilor.
4. **Piramida (2 p).** O piramidă cu baza pătrată, cu textura aplicată pe toate fețele (fiecare față are
   vârfurile și coordonatele de textură proprii).
5. **Cubul (1 p).** Un cub texturat pe toate fețele (`smmg::geometry::Box`).
6. **sRGB și corecția gamma (2 p).** Texturile se încarcă și ca sRGB (`TextureOptions{.srgb = true}`), deci
   GPU-ul le decodează în spațiu liniar. Lumina și amestecul se calculează liniar, iar fragment shader-ul
   codifică rezultatul pentru monitor (`pow(c, 1/2.2)`). Comparați cele două variante din ImGui, mai ales
   tranziția dintre fața luminată și cea din umbră.

## Bonus

- Modurile de repetare (`GL_REPEAT`, `GL_MIRRORED_REPEAT`, `GL_CLAMP_TO_EDGE`) și filtrările
  (`GL_NEAREST`, `GL_LINEAR`, mipmap) alese din ImGui; observați aliasing-ul fără mipmap-uri pe
  un plan mare văzut razant.
- Filtrarea anizotropă (`GL_TEXTURE_MAX_ANISOTROPY`, nucleu în OpenGL 4.6).

## Indicații

- Unitatea de textură se alege la legare (`texture.Bind(1)`), iar sampler-ul din shader primește numărul
  unității (`shader.Set("uTexture2", 1)`).
- Tastele cerute inițial erau I și D; D mută acum camera la dreapta, deci folosim I și O.
- Texturile de culoare (albedo) sunt aproape întotdeauna sRGB. Hărțile de normale, de înălțime sau de
  rugozitate sunt date, nu culori, și se încarcă liniar.
