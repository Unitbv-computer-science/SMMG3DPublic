file(GLOB_RECURSE engine_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE engine_headers CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

if(NOT SMMG_WITH_AUDIO)
    list(FILTER engine_sources EXCLUDE REGEX ".*/audio/Miniaudio\\.cpp$")
endif()
if(NOT SMMG_WITH_ASSIMP)
    list(FILTER engine_sources EXCLUDE REGEX ".*/renderer/Model\\.cpp$")
endif()

add_library(smmg_engine STATIC ${engine_sources} ${engine_headers})
add_library(smmg::engine ALIAS smmg_engine)
set_target_properties(smmg_engine PROPERTIES FOLDER "Engine")

target_include_directories(smmg_engine PUBLIC include)
target_link_libraries(smmg_engine PUBLIC glad glfw glm::glm PRIVATE stb)
target_compile_definitions(smmg_engine PUBLIC
    SMMG_RESOURCE_DIR="${SMMG_RESOURCE_DIR}"
    GLM_ENABLE_EXPERIMENTAL
    GLFW_INCLUDE_NONE
    $<$<CXX_COMPILER_ID:MSVC>:_CRT_SECURE_NO_WARNINGS NOMINMAX>)

if(SMMG_WITH_IMGUI)
    target_link_libraries(smmg_engine PUBLIC imgui)
    target_compile_definitions(smmg_engine PUBLIC SMMG_WITH_IMGUI=1)
endif()
if(SMMG_WITH_AUDIO)
    find_package(Threads REQUIRED)
    target_link_libraries(smmg_engine PRIVATE miniaudio Threads::Threads ${CMAKE_DL_LIBS})
    target_compile_definitions(smmg_engine PUBLIC SMMG_WITH_AUDIO=1)
    # Implementarea miniaudio si stb_vorbis: cod extern, fara avertismente.
    set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/src/audio/Miniaudio.cpp" PROPERTIES
        COMPILE_OPTIONS "$<IF:$<CXX_COMPILER_ID:MSVC>,/W0,-w>")
endif()
if(SMMG_WITH_ASSIMP)
    target_link_libraries(smmg_engine PUBLIC assimp::assimp)
    target_compile_definitions(smmg_engine PUBLIC SMMG_WITH_ASSIMP=1)
endif()

if(MSVC)
    target_compile_options(smmg_engine PRIVATE /W4 /utf-8 /permissive-)
    target_compile_options(smmg_engine INTERFACE /utf-8)
else()
    target_compile_options(smmg_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()
