#version 460 core
// Billboard instantiat: colturile dreptunghiului sunt intinse in spatiul camerei, deci fata e mereu spre noi.
layout(location = 0) in vec2 aCorner;
layout(location = 1) in vec4 iPositionSize; // xyz = centrul, w = latura
layout(location = 2) in vec4 iColor;
layout(location = 3) in float iRotation;

uniform mat4 uView;
uniform mat4 uProjection;

out vec2 vUV;
out vec4 vColor;

void main()
{
    float c = cos(iRotation);
    float s = sin(iRotation);
    vec2 corner = mat2(c, s, -s, c) * aCorner;
    vec4 center = uView * vec4(iPositionSize.xyz, 1.0);
    vec4 p = center + vec4(corner * iPositionSize.w, 0.0, 0.0);
    gl_Position = uProjection * p;
    vUV = aCorner + 0.5;
    vColor = iColor;
}
