# Fiecare laborator are un folder "starter" (scheletul pentru studenti) si,
# in repository-ul privat, un folder "solution" (rezolvarea).
# Cu Visual Studio: build/vs/labs/Laboratoare.sln le contine pe toate, iar fiecare laborator are si
# solutia lui, build/vs/labs/<laborator>/<laborator>.sln.
project(Laboratoare LANGUAGES C CXX)

file(GLOB lab_dirs RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lab[0-9][0-9]_*")
list(SORT lab_dirs)
foreach(dir IN LISTS lab_dirs)
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${dir}")
        smmg_add_folder(${dir} LAB)
    endif()
endforeach()
