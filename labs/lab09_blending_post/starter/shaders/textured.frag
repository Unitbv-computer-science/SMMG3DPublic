#version 460 core

in vec2 vTexCoords;

uniform sampler2D uTexture;
uniform vec2 uTiling = vec2(1.0);
uniform bool uAlphaTest = false;   // cerinta 1: pixelii aproape transparenti se arunca
uniform float uAlphaCutoff = 0.5;

out vec4 FragColor;

void main()
{
    vec4 color = texture(uTexture, vTexCoords * uTiling);
    // TODO (cerinta 1): daca uAlphaTest si alpha este sub uAlphaCutoff, aruncati fragmentul (discard).
    FragColor = color;
}
