#version 460 core

layout(location = 0) in vec3 aPosition; // deja in coordonate de lume
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords; // in metri, pentru repetarea texturilor

uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vTexCoords;

void main()
{
    vWorldPos = aPosition;
    vNormal = aNormal;
    vTexCoords = aTexCoords;
    gl_Position = uProjection * uView * vec4(aPosition, 1.0);
}
