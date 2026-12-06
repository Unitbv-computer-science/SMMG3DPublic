# SMMG3D – Sisteme moderne de modelare grafică 3D în C++

Engine-ul și laboratoarele cursului de grafică 3D de la Universitatea Transilvania din Brașov,
Facultatea de Matematică și Informatică.


## Ce conține

| Folder | Conținut |
| --- | --- |
| `engine/` | Biblioteca `smmg::engine`: aplicație, input, shadere, buffere, texturi, framebuffer, mesh, modele, cameră |
| `labs/` | Câte un folder per laborator: `README.md` cu îndrumarul și `starter/` cu scheletul de cod |
| `projects/` | Cele 26 de teme de proiect: fișa fiecărei teme (`README.md`) și scheletul de pornire (`starter/`) |
| `docs/` | Îndrumarul general (lucrul cu repository-ul) și lista îndrumarelor |
| `examples/engine_demo` | Demo: cameră, mesh-uri generate, texturi, Blinn-Phong, skybox |
| `examples/kit_demo` | Demo pentru kit-ul de proiect: teren SRTM cu imagine satelitară, cer zi–noapte, nori, particule, traseu, HUD |
| `examples/resurse_demo` | Demo pentru resursele comune: modele texturate încărcate din fișiere, sunet 3D, panoul de simulare |
| `resources/` | Shadere, texturi, modele (`resources/models`), sunete (`resources/sounds`) și date geografice (`resources/geo`: SRTM, Sentinel-2, GeoJSON) |
| `third_party/glad` | Încărcătorul OpenGL 4.6 core, generat cu glad2 |


## Îndrumare de laborator

Îndrumarul fiecărui laborator este `README.md` din folderul lui (`labs/labNN_nume/`): noțiuni
teoretice, rezultatul așteptat, cerințele punctate, bonusul, indicațiile și resursele. Lista completă
este în [docs/README.md](docs/README.md), iar [docs/lucrul-cu-repository-ul.md](docs/lucrul-cu-repository-ul.md)
explică clonarea, compilarea, salvarea lucrului și actualizările.

## Proiecte

Temele, cerințele comune și criteriile de evaluare sunt în [projects/README.md](projects/README.md); regulile,
etapele și kit-ul de proiect din engine sunt în [docs/proiecte.md](docs/proiecte.md). Fiecare temă are fișa ei în
`projects/pNN_nume/README.md`.

## Cerințe

- Placă video cu **OpenGL 4.6** (sala de laborator) sau cel puțin 4.5.
- **Windows:** Visual Studio 2022 cu „Desktop development with C++” (include CMake).
- **Linux:** `g++` 13+ sau `clang` 17+, `cmake` 3.24+, `ninja` și pachetele X11
  (`sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl-dev`).
- Conexiune la internet la prima configurare: CMake descarcă GLFW, GLM, stb, Dear ImGui, Assimp și miniaudio.

## Compilare și rulare

### Visual Studio: soluții (.sln)

1. Dublu click pe `Visual_Studio.bat` din folderul repository-ului. Scriptul generează cu CMake soluțiile
   în `build/vs` (prima dată durează câteva minute, pentru că se descarcă și se compilează dependențele) și
   deschide folderul `build/vs/Solutii`.
2. În `build/vs/Solutii` alegeți ce deschideți:
   - `lab01_triangle.bat`, `lab02_transforms.bat`, ... : soluția unui singur laborator;
   - `p01_zbor_avion.bat`, `p02_relief_srtm.bat`, ... : soluția unui singur proiect;
   - `_Laboratoare.bat`, `_Proiecte.bat`, `_SMMG3D.bat`: toate laboratoarele, toate proiectele, totul.

   Soluțiile sunt și direct în `build/vs/labs/<laborator>/<laborator>.sln` și
   `build/vs/projects/<proiect>/<proiect>.sln`.
3. Apăsați F5. Proiectul de pornire este deja setat (laboratorul sau proiectul din soluție).

Codul se modifică în `labs/...` și `projects/...`, nu în `build/vs`. După ce adăugați un fișier `.cpp` nou,
rulați din nou `Visual_Studio.bat` (sau compilați: CMake observă singur fișierele noi și reîncarcă soluția).
Nu copiați și nu mutați fișierele `.sln` / `.vcxproj`: conțin căi spre folderul în care au fost generate.


### Visual Studio: deschiderea folderului (fără .sln)

1. `File > Open > Folder...` și alegeți folderul repository-ului.
2. Așteptați configurarea CMake (prima dată durează câteva minute din cauza Assimp).
3. Din lista de ținte de lângă butonul verde alegeți laboratorul, de exemplu `lab01_triangle.exe`, și apăsați F5.

### Linie de comandă

```bash
cmake --preset linux            # sau: cmake --preset windows
cmake --build build/linux -j
./build/linux/bin/lab01_triangle
```

## Taste comune

| Tastă | Efect |
| --- | --- |
| Esc | Închide aplicația |
| F5 | Reîncarcă toate shaderele (fără recompilare) |
| Click dreapta + mouse | Rotește camera (în laboratoarele cu cameră) |
| W A S D, Q E, Shift | Mișcă camera, mai repede cu Shift |
| R | Resetează camera |

## Cum arată un laborator

```cpp
#include <smmg/smmg.h>

class MyLab : public smmg::Application {
    void OnInit() override { /* o singură dată: shadere, mesh-uri, texturi */ }
    void OnUpdate(float dt) override { /* logică și input */ }
    void OnRender() override { /* desenare */ }
    void OnGui() override { /* ferestre ImGui */ }
};

int main() { MyLab app; return app.Run(); }
```

Shaderele unui laborator stau în `labs/<lab>/<starter|solution>/shaders` și se citesc cu
`smmg::paths::Lab("shaders/x.vert")`. Resursele comune se citesc cu `smmg::paths::Resource("textures/x.png")`.

## Testare automată

Orice aplicație se poate închide singură după N cadre și poate salva ultimul cadru:

```bash
SMMG_MAX_FRAMES=5 SMMG_SCREENSHOT=cadru.png ./build/linux/bin/engine_demo
```
