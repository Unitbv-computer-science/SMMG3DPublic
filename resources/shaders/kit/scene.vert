#version 460 core
// Shader simplu pentru proiecte: o lumina directionala (soarele sau luna din smmg::fx::SkyState),
// lumina ambientala, textura sau culoare, culoarea varfurilor si ceata.
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;
layout(location = 4) in vec4 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vTexCoords;
out vec4 vColor;

void main()
{
    vec4 world = uModel * vec4(aPosition, 1.0);
    vWorldPos = world.xyz;
    vNormal = uNormalMatrix * aNormal;
    vTexCoords = aTexCoords;
    vColor = aColor;
    gl_Position = uProjection * uView * world;
}
