# Laborator 8 – Shadow mapping

**Scop:** umbre în timp real prin metoda shadow mapping: scena se randează o dată din punctul de vedere
al luminii (doar adâncimea), iar apoi fiecare fragment verifică dacă lumina ajunge la el.

**Curs asociat:** Săptămâna 8 – Umbre: shadow mapping, bias, PCF.

**Cod de bază:** `starter/main.cpp` desenează o podea și câteva cuburi luminate Blinn-Phong, fără umbre.
Shaderele pentru adâncime (`depth.vert/.frag`) sunt gata; `shadow.frag` are funcția `Shadow` de completat.

## Cerințe (10 puncte)

1. **Harta de umbre (2 p).**
   - Un framebuffer `DepthOnly` (2048 × 2048).
   - Matricea spațiului luminii: proiecție ortografică (lumină direcțională) × `lookAt` din poziția luminii.
   - Pasul 1: scena desenată cu `depthShader` în acest framebuffer.
   - Încă trei cuburi în scenă, cu poziții și orientări diferite.

   Harta de adâncime apare în ImGui.
2. **Testul de umbră (2 p).** Pasul 2 desenează scena normal. În fragment shader, poziția fragmentului în
   spațiul luminii se transformă în coordonate de textură și se compară adâncimea lui cu cea din hartă.
3. **Acneea (2 p).** Fără bias apar dungi pe suprafețele luminate („shadow acne”). Rezolvați întâi cu un
   bias fix, apoi cu un bias care crește cu unghiul dintre normală și lumină. ImGui alege varianta.
4. **În afara frustum-ului luminii (1 p).** Fragmentele dincolo de planul îndepărtat al luminii
   (`p.z > 1`) și cele din afara hărții nu sunt în umbră. Micșorați „Far lumina” ca să vedeți problema.
5. **Rezoluție și PCF (2 p).** Dimensiunea hărții se alege din ImGui (1024, 2048, 4096). Filtrarea PCF
   face media testului pe texelii vecini și înmoaie marginile umbrei.
6. **Lumina în mișcare (1 p).** Lumina se rotește pe un cerc deasupra scenei. Tasta **L** pornește
   rotația, tasta **K** o oprește.

## Bonus

- **Peter panning:** în pasul 1 desenați doar fețele din spate (`glCullFace(GL_FRONT)`) și comparați cu
  bias-ul mare.
- Umbre pentru o **lumină punctiformă**, cu un cubemap de adâncime (6 direcții).
- **Cascaded shadow maps:** mai multe hărți pentru distanțe diferite față de cameră.

## Indicații

- `shadowMap->Bind()` setează și viewport-ul la dimensiunea hărții. După pasul 1 reveniți la fereastră cu
  `smmg::gl::Framebuffer::BindDefault(Width(), Height())`.
- Coordonatele din clip space sunt între −1 și 1; harta de umbre se citește cu coordonate între 0 și 1.
- Componenta ambientală rămâne și în umbră; altfel umbrele sunt complet negre.
- Tasta S din documentul vechi mută acum camera, deci rotația se oprește cu K.
