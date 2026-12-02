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
    set(base "${CMAKE_CURRENT_SOURCE_DIR}/${name}")
    if(EXISTS "${base}/starter")
        smmg_add_lab(${name} "${base}/starter")
    endif()
    if(SMMG_BUILD_SOLUTIONS AND EXISTS "${base}/solution")
        smmg_add_lab(${name}_solution "${base}/solution")
    endif()
endfunction()
