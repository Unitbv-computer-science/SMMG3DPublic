# Laborator 9 – Stencil, blending, post-procesare

**Scop:** obiecte cu transparență (iarbă cu canal alfa și ferestre colorate), conturul obiectului
selectat cu stencil buffer și efecte aplicate întregii imagini după randarea într-un framebuffer.

**Curs asociat:** Săptămâna 9 – Buffere: adâncime, stencil, blending, framebuffer și post-procesare.

**Cod de bază:** `starter/main.cpp` desenează o podea de piatră, două cuburi, un smoc de iarbă și cinci
ferestre (`resources/textures/grass.png`, `window.png`, ambele cu canal alfa), fără transparență.
Fereastra ImGui are deja controalele.

## Cerințe (10 puncte)

1. **Iarba (2 p).** O rețea de 10 × 10 smocuri pe toată podeaua. În fragment shader pixelii aproape
   transparenți se aruncă cu `discard` (alpha test).
2. **Ferestrele (2 p).** Blending activat (`GL_SRC_ALPHA`, `GL_ONE_MINUS_SRC_ALPHA`), iar ferestrele se
   desenează de la cea mai îndepărtată la cea mai apropiată de cameră. Comparați din ImGui rezultatul fără
   sortare.
3. **Conturul (2 p).** Cubul selectat (tastele **1**, **2**, **0** sau ImGui) are un contur portocaliu,
   desenat cu stencil buffer. Conturul se vede și prin obiectele din față.
4. **Framebuffer-ul (2 p).** Scena se desenează într-un framebuffer cu culoare, adâncime și stencil, iar
   imaginea lui se aplică pe un dreptunghi care acoperă ecranul.
5. **Efecte (2 p).** Inversare, tonuri de gri, accentuare, blur și contur (nuclee 3 × 3), plus vignetă.

## Bonus

- **Billboard-uri:** smocurile de iarbă sunt câte un singur dreptunghi rotit mereu spre cameră (doar în
  jurul axei OY).
- Iarbă care se mișcă în vânt: vârfurile de sus se deplasează în vertex shader după un sinus în timp.
- **Bloom:** pixelii foarte luminoși se extrag, se estompează (blur gaussian în două treceri) și se adună
  peste imagine.

## Indicații

- Alpha test-ul nu are nevoie de sortare: fragmentul ori există complet, ori lipsește.
- Blending-ul amestecă fragmentul nou cu ce este deja în framebuffer, deci tot ce se află în spatele
  ferestrei trebuie desenat înaintea ei.
- Ordinea pentru contur: obiectele care nu au contur scriu 0 în stencil (sau nimic), obiectul selectat
  scrie 1, iar conturul se desenează doar unde stencil-ul nu este 1.
- Imaginea dintr-un framebuffer nu are MSAA; marginile pot părea mai zimțate decât fără post-procesare.
