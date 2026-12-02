#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;
layout(location = 3) in vec3 aTangent;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;

out vec3 vWorldPos;
out vec2 vTexCoords;
out mat3 vTBN; // coloanele: tangenta, bitangenta, normala (in spatiul lumii)

void main()
{
    vec4 world = uModel * vec4(aPosition, 1.0);
    vWorldPos = world.xyz;
    vTexCoords = aTexCoords;

    vec3 N = normalize(uNormalMatrix * aNormal);
    // TODO (cerinta 5): baza tangenta. Transformati tangenta in lume (mat3(uModel) * aTangent),
    // faceti-o perpendiculara pe N (T = normalize(T - dot(T, N) * N)), bitangenta B = cross(N, T),
    // apoi vTBN = mat3(T, B, N).
    vTBN = mat3(vec3(1.0, 0.0, 0.0), vec3(0.0, 0.0, 1.0), N);

    gl_Position = uProjection * uView * world;
}
