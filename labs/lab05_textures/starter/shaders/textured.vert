#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;
layout(location = 4) in vec4 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;

out vec3 vNormal;
out vec2 vTexCoords;
out vec3 vColor;

void main()
{
    vNormal = uNormalMatrix * aNormal;
    vTexCoords = aTexCoords;
    vColor = aColor.rgb;
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);
}
