#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec4 vClipPos;

uniform sampler2D uReflection;
uniform sampler2D uRefraction;
uniform sampler2D uRefractionDepth;   // adancimea scenei de sub apa (bonus)
uniform sampler2D uDudv;
uniform sampler2D uNormalMap;
uniform float uNear;
uniform float uFar;

uniform vec3 uViewPos;
uniform vec3 uLightDir;
uniform vec3 uLightColor = vec3(1.0, 0.95, 0.85);
uniform float uTime;
uniform float uTiling = 0.03;          // repetari ale hartilor pe metru
uniform float uDistortion = 0.02;      // cat de tare deformeaza harta DuDv imaginile
uniform float uRefractiveIndex = 1.33;
uniform vec3 uWaterColor = vec3(0.05, 0.22, 0.28);
uniform bool uUseMaps = true;          // cerinta 5: harta DuDv si harta de normale
uniform bool uUseFresnel = true;       // cerinta 5: altfel 50% reflexie, 50% refractie

out vec4 FragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);

    // TODO (cerinta 4): texturare proiectiva. Din vClipPos obtineti coordonatele normalizate
    // (impartire la w), apoi coordonatele de textura in [0, 1]. Refractia se citeste direct, reflexia
    // cu y intors (1 - y), pentru ca a fost randata de camera oglindita.
    //
    // TODO (cerinta 5): - deplasati coordonatele cu harta uDudv (valorile din [0, 1] devin [-1, 1],
    //                     inmultite cu uDistortion), esantionata la vWorldPos.xz * uTiling + miscare in timp;
    //                   - perturbati normala cu uNormalMap (in harta, "sus" este axa z);
    //                   - amestecati refractia si reflexia cu Fresnel (Schlick, n = uRefractiveIndex).
    vec3 color = uWaterColor;

    // TODO (cerinta 3): stralucirea soarelui pe valuri, Blinn-Phong cu exponent mare (de exemplu 256).

    float distance = length(uViewPos - vWorldPos);
    float fog = 1.0 - exp(-pow(distance * 0.0018, 2.0));
    FragColor = vec4(mix(color, vec3(0.70, 0.78, 0.86), fog), 1.0);
}
