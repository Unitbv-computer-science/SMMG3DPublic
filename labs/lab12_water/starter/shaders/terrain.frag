#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoords;

uniform sampler2D uGrass;
uniform sampler2D uRock;
uniform sampler2D uSand;
uniform float uWaterLevel;
uniform vec3 uLightDir;
uniform vec3 uViewPos;
uniform vec3 uFogColor = vec3(0.70, 0.78, 0.86);

out vec4 FragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec2 uv = vTexCoords * 0.12;

    // Texturarea din laboratorul 11, plus nisip langa apa si sub apa.
    vec3 grass = texture(uGrass, uv).rgb;
    vec3 rock = texture(uRock, uv * 0.7).rgb;
    vec3 sand = texture(uSand, uv).rgb * vec3(1.05, 0.95, 0.75);
    vec3 albedo = mix(grass, rock, 1.0 - smoothstep(0.7, 0.86, N.y));
    albedo = mix(sand, albedo, smoothstep(uWaterLevel + 0.5, uWaterLevel + 3.0, vWorldPos.y));

    vec3 L = normalize(-uLightDir);
    float diffuse = max(dot(N, L), 0.0);
    vec3 color = albedo * (vec3(1.0, 0.96, 0.88) * diffuse + vec3(0.25, 0.30, 0.38) * (0.5 + 0.5 * N.y));

    float distance = length(uViewPos - vWorldPos);
    float fog = 1.0 - exp(-pow(distance * 0.0018, 2.0));
    FragColor = vec4(mix(color, uFogColor, fog), 1.0);
}
