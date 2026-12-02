#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoords;
in vec4 vLightSpacePos;

uniform sampler2D uDiffuseMap;
uniform sampler2D uShadowMap;
uniform vec2 uTiling = vec2(1.0);
uniform vec3 uLightPos;
uniform vec3 uViewPos;

uniform bool uShadows = true;
uniform int uBiasMode = 2;      // 0 = fara bias, 1 = bias fix, 2 = bias dupa panta
uniform float uBias = 0.005;
uniform bool uClipOutside = true;
uniform int uPcfRadius = 1;     // 0 = un singur esantion, 1 = 3x3, 2 = 5x5

out vec4 FragColor;

// Intoarce cat de mult este fragmentul in umbra: 0 = luminat, 1 = complet in umbra.
float Shadow(vec3 N, vec3 L)
{
    // TODO (cerinta 2): coordonatele fragmentului in harta de umbre:
    //   vec3 p = vLightSpacePos.xyz / vLightSpacePos.w;   p = p * 0.5 + 0.5;
    // Fragmentul este in umbra daca adancimea lui (p.z) este mai mare decat cea din harta
    // (texture(uShadowMap, p.xy).r), adica lumina s-a oprit pe ceva mai apropiat.
    //
    // TODO (cerinta 3): scadeti un bias din p.z dupa uBiasMode: 0 = fara, 1 = uBias,
    //   2 = max(uBias * (1 - dot(N, L)), uBias * 0.1).
    // TODO (cerinta 4): daca uClipOutside si p.z > 1, fragmentul nu este in umbra.
    // TODO (cerinta 5): PCF - media testului pe (2 * uPcfRadius + 1)^2 texeli vecini
    //   (dimensiunea unui texel: 1.0 / vec2(textureSize(uShadowMap, 0))).
    return 0.0;
}

void main()
{
    vec3 albedo = texture(uDiffuseMap, vTexCoords * uTiling).rgb;
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 H = normalize(L + V);

    float diff = max(dot(N, L), 0.0);
    float spec = diff > 0.0 ? pow(max(dot(N, H), 0.0), 64.0) : 0.0;
    float shadow = uShadows ? Shadow(N, L) : 0.0;

    // Umbra stinge doar lumina directa; componenta ambientala ramane.
    vec3 color = 0.2 * albedo + (1.0 - shadow) * (diff * albedo + 0.3 * spec);
    FragColor = vec4(color, 1.0);
}
