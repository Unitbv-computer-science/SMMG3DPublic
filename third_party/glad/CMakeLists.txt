# glad2, generat pentru OpenGL 4.6 core:
#   python -m glad --api gl:core=4.6 --out-path third_party/glad c
add_library(glad STATIC src/gl.c)
target_include_directories(glad PUBLIC include)
set_target_properties(glad PROPERTIES FOLDER "ThirdParty")
