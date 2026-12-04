#version 460 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoords;
in vec4 vColor;

uniform sampler2D uTexture;
uniform bool uUseTexture = false;
uniform vec2 uTiling = vec2(1.0);
uniform vec4 uColor = vec4(1.0);          // inmultita cu textura si cu culoarea varfurilor
uniform vec3 uEmissive = vec3(0.0);       // lumina proprie (geamuri aprinse, faruri, lava)

uniform vec3 uLightDir = vec3(0.3, 0.8, 0.5); // directia SPRE lumina
uniform vec3 uLightColor = vec3(1.0);
uniform vec3 uAmbient = vec3(0.3);
uniform vec3 uViewPos;
uniform float uSpecular = 0.2;
uniform float uShininess = 32.0;

uniform vec3 uFogColor = vec3(0.7, 0.8, 0.9);
uniform float uFogDensity = 0.0;          // 0 = fara ceata; de exemplu 0.00005 pentru un teren de 20 km

out vec4 FragColor;

void main()
{
    vec4 albedo = uColor * vColor;
    if (uUseTexture) {
        albedo *= texture(uTexture, vTexCoords * uTiling);
    }
    vec3 N = normalize(vNormal);
    if (!gl_FrontFacing) {
        N = -N;
    }
    vec3 L = normalize(uLightDir);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 H = normalize(L + V);
    float diff = max(dot(N, L), 0.0);
    float spec = diff > 0.0 ? pow(max(dot(N, H), 0.0), uShininess) : 0.0;
    vec3 color = albedo.rgb * (uAmbient + diff * uLightColor) + uSpecular * spec * uLightColor + uEmissive;

    float dist = length(uViewPos - vWorldPos);
    float fog = 1.0 - exp(-pow(uFogDensity * dist, 2.0));
    color = mix(color, uFogColor, clamp(fog, 0.0, 1.0));
    FragColor = vec4(color, albedo.a);
}
