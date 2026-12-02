#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoords;

uniform sampler2D uGrass;
uniform sampler2D uRock;
uniform sampler2D uSnow;
uniform float uTiling = 0.12;      // repetari pe metru
uniform float uSnowHeight = 48.0;  // de la ce inaltime incepe zapada
uniform float uRockSlope = 0.78;   // sub aceasta valoare a lui N.y panta devine stanca

uniform vec3 uLightDir = normalize(vec3(-0.5, -0.8, -0.3)); // directia in care merge lumina
uniform vec3 uViewPos;
uniform vec3 uFogColor = vec3(0.70, 0.78, 0.86);
uniform float uFogDensity = 0.0025;
uniform bool uShowLod = false;
uniform int uLod;

out vec4 FragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec2 uv = vTexCoords * uTiling;

    // TODO (cerinta 4): amestecati iarba, stanca si zapada:
    //  - stanca unde panta este mare: ponderea creste cand N.y scade sub uRockSlope (smoothstep)
    //  - zapada peste uSnowHeight (vWorldPos.y), dar doar pe zonele aproape plane
    vec3 albedo = texture(uGrass, uv).rgb;

    if (uShowLod) {
        const vec3 lodColors[3] = vec3[](vec3(1.0, 0.35, 0.3), vec3(0.35, 1.0, 0.35), vec3(0.35, 0.5, 1.0));
        albedo *= lodColors[clamp(uLod, 0, 2)];
    }

    // TODO (cerinta 3): lumina directionala uLightDir (componenta difuza) plus o lumina ambientala.
    vec3 color = albedo;

    // Ceata exponentiala: ascunde marginea terenului si da senzatia de distanta.
    float distance = length(uViewPos - vWorldPos);
    float fog = 1.0 - exp(-pow(distance * uFogDensity, 2.0));
    FragColor = vec4(mix(color, uFogColor, fog), 1.0);
}
