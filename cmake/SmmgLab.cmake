# smmg_add_lab(<target> <folder>)
#
# Creeaza un executabil pentru un laborator. Toate fisierele .cpp din <folder>
# sunt compilate, iar shaderele raman langa cod si se citesc direct din
# <folder>/shaders (le puteti modifica fara recompilare; apasati F5 in
# aplicatie pentru reincarcare).
function(smmg_add_lab target folder)
    file(GLOB lab_sources CONFIGURE_DEPENDS "${folder}/*.cpp" "${folder}/*.h")
    file(GLOB lab_shaders CONFIGURE_DEPENDS "${folder}/shaders/*")
    add_executable(${target} ${lab_sources} ${lab_shaders})
    source_group("Shaders" FILES ${lab_shaders})
    target_link_libraries(${target} PRIVATE smmg::engine)
    target_compile_definitions(${target} PRIVATE SMMG_LAB_DIR="${folder}")
    set_target_properties(${target} PROPERTIES
        FOLDER "Labs"
        VS_DEBUGGER_WORKING_DIRECTORY "${folder}")
endfunction()

# smmg_add_lab_pair(<numeLab>)
#
# Pentru labs/<numeLab>/starter si (daca exista si e activat) labs/<numeLab>/solution.
function(smmg_add_lab_pair name)
    if(IS_ABSOLUTE "${name}")
        set(base "${name}")
        get_filename_component(name "${base}" NAME)
    else()
        set(base "${CMAKE_CURRENT_SOURCE_DIR}/${name}")
    endif()
    if(EXISTS "${base}/starter")
        smmg_add_lab(${name} "${base}/starter")
    endif()
    if(SMMG_BUILD_SOLUTIONS AND EXISTS "${base}/solution")
        smmg_add_lab(${name}_solution "${base}/solution")
    endif()
endfunction()

# smmg_add_project_pair(<numeProiect>)
#
# Ca smmg_add_lab_pair, pentru projects/<numeProiect>/starter si projects/<numeProiect>/solution.
# Rezolvarile (doar in repository-ul privat) pot folosi si codul din projects/_comun.
function(smmg_add_project_pair name)
    if(IS_ABSOLUTE "${name}")
        set(base "${name}")
        get_filename_component(name "${base}" NAME)
    else()
        set(base "${CMAKE_CURRENT_SOURCE_DIR}/${name}")
    endif()
    if(EXISTS "${base}/starter")
        smmg_add_lab(${name} "${base}/starter")
        set_target_properties(${name} PROPERTIES FOLDER "Projects")
    endif()
    if(SMMG_BUILD_SOLUTIONS AND EXISTS "${base}/solution")
        smmg_add_lab(${name}_solution "${base}/solution")
        get_filename_component(common "${base}/../_comun" ABSOLUTE)
        target_include_directories(${name}_solution PRIVATE "${common}")
        target_compile_definitions(${name}_solution PRIVATE SMMG_COMMON_DIR="${common}")
        set_target_properties(${name}_solution PROPERTIES FOLDER "Projects")
    endif()
endfunction()

# smmg_add_folder(<nume> LAB|PROJECT)
#
# Adauga laboratorul / proiectul <nume> (subfolder al folderului curent) cu propriul project(), astfel incat
# generatorul Visual Studio sa scrie pentru el o solutie separata: build/vs/<labs|projects>/<nume>/<nume>.sln,
# cu scheletul, rezolvarea (doar in repository-ul privat) si engine-ul. Proiectul pornit cu F5 este rezolvarea,
# daca exista, altfel scheletul.
#
# project() trebuie sa fie intr-un CMakeLists.txt propriu; il generam in folderul de build, ca folderele
# laboratoarelor sa ramana curate.
function(smmg_add_folder name kind)
    set(base "${CMAKE_CURRENT_SOURCE_DIR}/${name}")
    if(kind STREQUAL "PROJECT")
        set(add smmg_add_project_pair)
    else()
        set(add smmg_add_lab_pair)
    endif()
    set(start "${name}")
    if(SMMG_BUILD_SOLUTIONS AND EXISTS "${base}/solution")
        set(start "${name}_solution")
    endif()
    set(gen "${CMAKE_BINARY_DIR}/_folders/${name}")
    file(CONFIGURE OUTPUT "${gen}/CMakeLists.txt" CONTENT "# Generat de smmg_add_folder (cmake/SmmgLab.cmake). Nu modificati.
project(${name} LANGUAGES C CXX)
${add}(\"${base}\")
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT ${start})
" @ONLY)
    add_subdirectory("${gen}" "${CMAKE_CURRENT_BINARY_DIR}/${name}")

    # Cu generatorul Visual Studio: cate un fisier .bat in build/vs/Solutii care deschide solutia.
    if(CMAKE_GENERATOR MATCHES "Visual Studio")
        file(RELATIVE_PATH rel "${CMAKE_BINARY_DIR}/Solutii" "${CMAKE_CURRENT_BINARY_DIR}/${name}/${name}.sln")
        string(REPLACE "/" "\\" rel "${rel}")
        smmg_write_sln_launcher("${name}.bat" "${rel}")
    endif()
endfunction()

# Scrie build/vs/Solutii/<bat>, care deschide solutia <rel> (cale relativa la folderul Solutii, cu "\").
# Fisierele .bat se scriu la configurare, iar .sln abia la generare: daca configurarea a esuat sau nu
# s-a terminat, lansatorul explica ce trebuie facut in loc de eroarea Windows "cannot find".
function(smmg_write_sln_launcher bat rel)
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/Solutii/${bat}" CONTENT [=[
@echo off
if exist "%~dp0@rel@" (
    start "" "%~dp0@rel@"
    exit /b 0
)
echo Solutia @rel@ nu a fost generata inca.
echo Rulati Visual_Studio.bat din folderul repository-ului si asteptati mesajul de la final
echo ("Solutiile sunt in build\vs"). Daca apare o eroare de descarcare, rulati-l din nou.
pause
]=] @ONLY NEWLINE_STYLE CRLF)
endfunction()
