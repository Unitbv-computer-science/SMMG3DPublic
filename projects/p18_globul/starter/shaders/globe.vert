#version 460 core
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vLocal;
out vec3 vNormal;
out vec2 vTexCoords;

void main()
{
    vLocal = aPosition;
    vNormal = mat3(uModel) * aNormal;
    vTexCoords = aTexCoords;
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);
}
