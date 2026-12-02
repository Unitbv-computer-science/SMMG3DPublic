#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

uniform mat4 uView;
uniform mat4 uProjection;
// Planul de taiere (a, b, c, d): se pastreaza punctele cu a*x + b*y + c*z + d >= 0.
uniform vec4 uClipPlane = vec4(0.0, 1.0, 0.0, 1e6);

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vTexCoords;

void main()
{
    vWorldPos = aPosition;
    vNormal = aNormal;
    vTexCoords = aTexCoords;
    // TODO (cerinta 4): gl_ClipDistance[0] = distanta (cu semn) de la varf la planul uClipPlane.
    // Valorile negative sunt taiate cand GL_CLIP_DISTANCE0 este activ.
    gl_Position = uProjection * uView * vec4(aPosition, 1.0);
}
