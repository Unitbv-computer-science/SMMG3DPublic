# Proiectele de semestru. Fiecare are un README.md cu cerintele, un folder "starter" (punctul de plecare al
# echipei) si, in repository-ul privat, un folder "solution" (rezolvarea de referinta).
# Cu Visual Studio: build/vs/projects/Proiecte.sln le contine pe toate, iar fiecare proiect are si
# solutia lui, build/vs/projects/<proiect>/<proiect>.sln.
project(Proiecte LANGUAGES C CXX)

file(GLOB project_dirs RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/p[0-9][0-9]_*")
list(SORT project_dirs)
foreach(dir IN LISTS project_dirs)
    if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${dir}")
        smmg_add_folder(${dir} PROJECT)
    endif()
endforeach()
