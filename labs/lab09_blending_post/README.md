# Laborator 9 – Stencil, blending, post-procesare

**Scop:** obiecte cu transparență (iarbă cu canal alfa și ferestre colorate), conturul obiectului
selectat cu stencil buffer și efecte aplicate întregii imagini după randarea într-un framebuffer.

**Curs asociat:** Săptămâna 9 – Buffere: adâncime, stencil, blending, framebuffer și post-procesare.

**Cod de bază:** `starter/main.cpp` desenează o podea de piatră, două cuburi, un smoc de iarbă și cinci
ferestre (`resources/textures/grass.png`, `window.png`, ambele cu canal alfa), fără transparență.
Fereastra ImGui are deja controalele.

## Pregătire

1. Salvați lucrul de la laboratorul anterior (`git commit`) și aduceți ultima versiune a repository-ului (`git pull`), ca în [îndrumarul general](../../docs/lucrul-cu-repository-ul.md).
2. În Visual Studio alegeți ținta **`lab09_blending_post.exe`** și rulați cu F5. Fără modificări, aplicația pornește și afișează scena de pornire descrisă mai sus.
3. Lucrați în `labs/lab09_blending_post/starter/`. Locurile de completat sunt marcate cu `TODO (cerinta N)`.

## Noțiuni teoretice

**Alpha test.** Pentru iarbă, frunze sau garduri folosim texturi cu canal alfa. Fragmentele aproape
transparente se aruncă din shader cu `discard`; restul se desenează normal, cu test de adâncime.

**Blending.** Pentru sticlă sau apă vrem amestec: culoarea nouă se combină cu cea deja aflată în
framebuffer, de obicei `alfa · sursă + (1 − alfa) · destinație`. Ordinea contează: obiectele opace se
desenează întâi, iar cele transparente **sortate de la cel mai îndepărtat la cel mai apropiat** de
cameră, altfel cele din față le ascund pe cele din spate prin testul de adâncime.

**Stencil buffer.** Un buffer suplimentar de 8 biți pe pixel în care putem „marca” zone ale ecranului și
apoi desena doar acolo (sau doar în afara lor). Un contur de selecție se face desenând obiectul și
marcând pixelii lui, apoi desenând obiectul puțin mărit, într-o culoare plină, doar unde nu e marcat.

**Framebuffer-e proprii.** În loc să desenăm direct pe ecran, desenăm scena într-un *framebuffer
object* (FBO) care are o textură de culoare și un buffer de adâncime și stencil. Apoi desenăm un
dreptunghi pe tot ecranul cu această textură, iar fragment shader-ul o poate prelucra.

**Post-procesare.** Pe imaginea scenei aplicăm efecte: inversarea culorilor, tonuri de gri (luminanța
ponderată, ochiul fiind mai sensibil la verde), sau **convoluții 3 × 3**, în care fiecare pixel nou este
suma ponderată a vecinilor: accentuare, blur, detectarea muchiilor. O vignetă întunecă marginile.

## Rezultatul așteptat

![Laborator 9 – Stencil, blending, post-procesare – rezultatul așteptat](img/rezultat.jpg)

*Captură din aplicația cu toate cerințele rezolvate.*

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

## Resurse

- [Learn OpenGL – Blending](https://learnopengl.com/Advanced-OpenGL/Blending)
- [Learn OpenGL – Stencil testing](https://learnopengl.com/Advanced-OpenGL/Stencil-testing)
- [Learn OpenGL – Framebuffers](https://learnopengl.com/Advanced-OpenGL/Framebuffers)
- [Texturi gratuite: ambientCG](https://ambientcg.com)
- Cursul asociat și [îndrumarul general](../../docs/lucrul-cu-repository-ul.md)
