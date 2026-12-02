#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoords;

uniform sampler2D uDiffuseMap;
uniform vec2 uTiling = vec2(1.0);
uniform vec3 uLightDir = normalize(vec3(-0.4, -1.0, -0.3)); // directia in care merge lumina
uniform vec3 uLightColor = vec3(1.0);
uniform vec3 uViewPos;
uniform float uAmbient = 0.15;
uniform float uSpecular = 0.4;
uniform float uShininess = 32.0;

out vec4 FragColor;

void main()
{
    vec3 albedo = texture(uDiffuseMap, vTexCoords * uTiling).rgb;
    vec3 N = normalize(vNormal);
    vec3 L = normalize(-uLightDir);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 H = normalize(L + V); // vectorul median (Blinn-Phong)

    float diff = max(dot(N, L), 0.0);
    float spec = diff > 0.0 ? pow(max(dot(N, H), 0.0), uShininess) : 0.0;

    vec3 color = uAmbient * albedo + diff * albedo * uLightColor + uSpecular * spec * uLightColor;
    FragColor = vec4(color, 1.0);
}
