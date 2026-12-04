@echo off
rem Genereaza solutiile Visual Studio (.sln) pentru engine, laboratoare si proiecte si deschide folderul cu ele.
rem Prima rulare dureaza cateva minute: CMake descarca GLFW, GLM, stb, Dear ImGui si Assimp.
rem Rulati din nou dupa ce adaugati fisiere .cpp sau un laborator / proiect nou.
setlocal
cd /d "%~dp0"

set "CMAKE=cmake"
where cmake >nul 2>nul
if errorlevel 1 (
    rem CMake-ul inclus in Visual Studio ("Desktop development with C++").
    for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do (
        set "CMAKE=%%i\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
    )
)

"%CMAKE%" --preset vs
if errorlevel 1 (
    echo.
    echo Generarea a esuat. Verificati ca Visual Studio 2022 sau mai nou are instalat
    echo "Desktop development with C++" si ca aveti conexiune la internet.
    pause
    exit /b 1
)

echo.
echo Solutiile sunt in build\vs. In build\vs\Solutii aveti cate un fisier care deschide fiecare solutie:
echo   _SMMG3D.bat       totul (engine, exemple, laboratoare, proiecte)
echo   _Laboratoare.bat  toate laboratoarele
echo   _Proiecte.bat     toate proiectele
echo   lab01_triangle.bat, ..., p01_zbor_avion.bat, ...  cate o solutie pentru fiecare laborator si proiect
start "" "build\vs\Solutii"
