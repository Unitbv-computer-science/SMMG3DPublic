cmake_minimum_required(VERSION 3.24)

project(SMMG3D
    VERSION 0.1.0
    DESCRIPTION "Sisteme moderne de modelare grafica 3D in C++ - engine si laboratoare"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Toate executabilele ajung in build/bin, ca sa fie usor de gasit.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

option(SMMG_WITH_ASSIMP "Incarcarea modelelor 3D cu Assimp" ON)
option(SMMG_WITH_IMGUI "Panouri de parametri cu Dear ImGui" ON)
option(SMMG_BUILD_EXAMPLES "Compileaza exemplele" ON)
option(SMMG_BUILD_LABS "Compileaza laboratoarele" ON)
option(SMMG_BUILD_PROJECTS "Compileaza proiectele" ON)
option(SMMG_BUILD_SOLUTIONS "Compileaza si solutiile laboratoarelor (doar in repository-ul privat)" ON)

set(SMMG_RESOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resources" CACHE PATH "Folderul cu resurse comune")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(Dependencies)
include(SmmgLab)

add_subdirectory(third_party/glad)
add_subdirectory(engine)

if(SMMG_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(SMMG_BUILD_LABS)
    add_subdirectory(labs)
endif()

if(SMMG_BUILD_PROJECTS)
    add_subdirectory(projects)
endif()

# Cu generatorul Visual Studio: build/vs/Solutii are cate un .bat care deschide fiecare solutie
# (cele pentru laboratoare si proiecte sunt scrise de smmg_add_folder).
if(CMAKE_GENERATOR MATCHES "Visual Studio")
    foreach(sln IN ITEMS "SMMG3D" "labs/Laboratoare" "projects/Proiecte")
        get_filename_component(sln_name "${sln}" NAME)
        string(REPLACE "/" "\\" sln_path "${sln}")
        file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/Solutii/_${sln_name}.bat"
             CONTENT "@start \"\" \"%~dp0..\\${sln_path}.sln\"\n" @ONLY NEWLINE_STYLE CRLF)
    endforeach()
endif()
