#version 460 core

in vec3 vNormal;
in vec2 vTexCoords;
in vec3 vColor;

uniform sampler2D uTexture1;   // caramizi
uniform sampler2D uTexture2;   // pietre
uniform float uMix;            // 0 = doar prima textura, 1 = doar a doua
uniform bool uUseVertexColor;
uniform bool uGammaCorrect;    // cerinta 6: iesirea se codifica sRGB
uniform vec2 uTiling = vec2(1.0);

out vec4 FragColor;

void main()
{
    vec2 uv = vTexCoords * uTiling;

    // TODO (cerinta 1): culoarea vine din textura: texture(uTexture1, uv).rgb.
    // TODO (cerinta 2): amestecati cele doua texturi cu mix(..., ..., uMix).
    vec3 color = normalize(vNormal) * 0.5 + 0.5;

    // TODO (cerinta 3): daca uUseVertexColor, inmultiti culoarea cu vColor.

    // O lumina directionala simpla, ca sa se vada diferenta dintre spatiul liniar si sRGB.
    float light = 0.15 + 0.85 * max(dot(normalize(vNormal), normalize(vec3(0.5, 0.8, 0.6))), 0.0);
    color *= light;

    // TODO (cerinta 6): daca uGammaCorrect, codificati rezultatul pentru monitor: pow(color, 1 / 2.2).
    FragColor = vec4(color, 1.0);
}
