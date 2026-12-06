# Îndrumar general – lucrul cu repository-ul de laborator

Toate laboratoarele folosesc același repository,
[SMMG3DPublic](https://github.com/Unitbv-computer-science/SMMG3DPublic). În el găsiți engine-ul cursului
(`engine/`), resursele comune (`resources/`) și, pentru fiecare laborator, un folder `labs/labNN_nume/`
cu îndrumarul (`README.md`) și codul de pornire (`starter/`). Nu mai descărcați biblioteci și nu mai
configurați proiecte de mână: CMake aduce automat GLFW, GLM, stb_image, Dear ImGui, Assimp și miniaudio.

## 1. Ce vă trebuie

- **Windows:** Visual Studio 2022 cu componenta „Desktop development with C++” (include CMake) și
  [Git for Windows](https://git-scm.com/download/win).
- **Linux:** `g++` 13+ sau `clang` 17+, `cmake` 3.24+, `ninja`, `git` și pachetele de dezvoltare X11
  (lista exactă este în `README.md` din rădăcina repository-ului).
- O placă video cu OpenGL 4.5 sau mai nou. Calculatoarele din laborator au OpenGL 4.6.
- Conexiune la internet la prima configurare (CMake descarcă bibliotecile).

## 2. Prima dată: clonarea

Clonați repository-ul o singură dată, la primul laborator, într-un folder fără spații sau diacritice în
cale (de exemplu `D:\SMMG3D`):

- din linia de comandă: `git clone https://github.com/Unitbv-computer-science/SMMG3DPublic.git`
- sau din Visual Studio: *Clone a repository* și lipiți adresa de mai sus.

**Recomandat:** faceți un *fork* al repository-ului în contul vostru de GitHub și clonați fork-ul. Așa
vă păstrați lucrul de la o săptămână la alta, chiar dacă lucrați pe alt calculator.

## 3. Compilare și rulare

**Visual Studio, cu soluții (.sln)** (recomandat)

1. Dublu click pe `Visual_Studio.bat` din folderul repository-ului. Prima dată durează câteva minute.
2. Se deschide folderul `build/vs/Solutii`: dublu click pe laboratorul vostru (de exemplu
   `lab01_triangle.bat`) sau pe proiectul echipei (de exemplu `p01_zbor_avion.bat`).
3. Apăsați F5.

Fișierele `.sln` se regenerează, deci nu le mutați și nu le puneți în git; lucrați în `labs/` și `projects/`.

**Visual Studio, cu folderul deschis direct**

1. `File > Open > Folder...` și alegeți folderul repository-ului.
2. Așteptați să se termine configurarea CMake (prima dată durează câteva minute, din cauza Assimp).
3. Din lista de ținte de lângă butonul verde de rulare alegeți laboratorul, de exemplu
   `lab01_triangle.exe`, și apăsați F5.

**Linie de comandă:** `cmake --preset windows` (sau `linux`), apoi `cmake --build build/windows` și
rulați executabilul din `build/windows/bin/`.

## 4. Unde lucrați

- Modificați doar fișierele din `labs/labNN_nume/starter/` (codul C++ și folderul `shaders/`).
- Locurile de completat sunt marcate în cod cu `TODO` și numărul cerinței din îndrumar.
- Shaderele se citesc de pe disc la pornire. Apăsați **F5** în fereastra aplicației ca să le reîncărcați
  fără să recompilați; erorile de compilare GLSL apar în consolă.
- Nu modificați `engine/` decât dacă un îndrumar vă cere explicit.

Taste comune tuturor aplicațiilor: **Esc** închide, **F5** reîncarcă shaderele, **click dreapta + mouse**
rotește camera, **W A S D / Q E** o mișcă (cu **Shift** mai repede), **R** o resetează.

## 5. Salvarea lucrului și actualizările

Laboratoarele noi apar în repository pe parcursul semestrului. Ca să le primiți fără să vă pierdeți
modificările:

1. La primul laborator creați-vă o ramură proprie: `git switch -c lucru`.
2. La sfârșitul fiecărui laborator salvați: `git add -A` și `git commit -m "Laborator N"`. Dacă lucrați
   pe un fork, trimiteți și pe GitHub cu `git push`.
3. La începutul unui laborator nou aduceți actualizările:
   - pe clone-ul direct: `git pull origin main`;
   - pe un fork: o singură dată
     `git remote add upstream https://github.com/Unitbv-computer-science/SMMG3DPublic.git`,
     apoi de fiecare dată `git pull upstream main`.

Pentru că fiecare laborator are folderul lui, actualizările nu se suprapun cu fișierele modificate de
voi.

## 6. Probleme frecvente

| Problemă | Soluție |
| --- | --- |
| Configurarea CMake eșuează la descărcare | Verificați conexiunea la internet și reporniți configurarea (`Project > Delete Cache and Reconfigure`). |
| Ținta laboratorului nu apare în listă | Așteptați terminarea configurării CMake; după `git pull`, salvați `CMakeLists.txt` sau reconfigurați. |
| „Nu pot crea contextul OpenGL 4.6” | Actualizați driverul plăcii video; pe laptopuri cu două plăci rulați aplicația pe placa dedicată. |
| Ecran negru, fără erori | Uitați-vă în consolă: engine-ul afișează automat erorile OpenGL și erorile shaderelor. |
| Shaderul modificat nu are efect | Apăsați F5 în aplicație sau verificați că ați salvat fișierul din `starter/shaders`. |

## 7. Resurse comune

- J. de Vries, *Learn OpenGL*, [learnopengl.com](https://learnopengl.com) – tutorialele pe care se
  sprijină majoritatea laboratoarelor.
- [docs.gl](https://docs.gl) – documentația funcțiilor OpenGL, cu versiunea în care au apărut.
- [Documentația GLM](https://github.com/g-truc/glm/blob/master/manual.md) și
  [Dear ImGui](https://github.com/ocornut/imgui).
- [RenderDoc](https://renderdoc.org) – depanatorul grafic: vedeți fiecare apel de desenare, texturile și
  bufferele unui cadru.
