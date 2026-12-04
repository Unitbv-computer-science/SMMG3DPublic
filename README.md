# SMMG3D – Sisteme moderne de modelare grafică 3D în C++

Engine-ul și laboratoarele cursului de grafică 3D de la Universitatea Transilvania din Brașov,
Facultatea de Matematică și Informatică.


## Ce conține

| Folder | Conținut |
| --- | --- |
| `engine/` | Biblioteca `smmg::engine`: aplicație, input, shadere, buffere, texturi, framebuffer, mesh, modele, cameră |
| `labs/` | Câte un folder per laborator: `README.md` cu îndrumarul și `starter/` cu scheletul de cod |
| `docs/` | Îndrumarul general (lucrul cu repository-ul) și lista îndrumarelor |
| `examples/engine_demo` | Demo: cameră, mesh-uri generate, texturi, Blinn-Phong, skybox |
| `resources/` | Shadere, texturi și modele comune |
| `third_party/glad` | Încărcătorul OpenGL 4.6 core, generat cu glad2 |

## Îndrumare de laborator

Îndrumarul fiecărui laborator este `README.md` din folderul lui (`labs/labNN_nume/`): noțiuni
teoretice, rezultatul așteptat, cerințele punctate, bonusul, indicațiile și resursele. Lista completă
este în [docs/README.md](docs/README.md), iar [docs/lucrul-cu-repository-ul.md](docs/lucrul-cu-repository-ul.md)
explică clonarea, compilarea, salvarea lucrului și actualizările.

## Cerințe

- Placă video cu **OpenGL 4.6** (sala de laborator) sau cel puțin 4.5.
- **Windows:** Visual Studio 2022 cu „Desktop development with C++” (include CMake).
- **Linux:** `g++` 13+ sau `clang` 17+, `cmake` 3.24+, `ninja` și pachetele X11
  (`sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl-dev`).
- Conexiune la internet la prima configurare: CMake descarcă GLFW, GLM, stb, Dear ImGui și Assimp.

## Compilare și rulare

### Visual Studio 2022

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
