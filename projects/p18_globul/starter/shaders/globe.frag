#version 460 core
in vec3 vLocal;
in vec3 vNormal;
in vec2 vTexCoords;

uniform sampler2D uColorMap;
uniform vec3 uSunDir;

out vec4 FragColor;

void main()
{
    // TODO (cerinta 1): coordonatele de textura din latitudine si longitudine (vLocal), la fel ca
    // geo::LatLonToSphere: longitudinea 0 pe +Z, estul spre +X, nordul pe +Y. Atentie la cusatura de la 180 de grade.
    vec3 albedo = texture(uColorMap, vTexCoords).rgb;

    // TODO (cerinta 4): relief din earth_normal.png (spatiul tangent: x spre est, y spre nord).
    vec3 N = normalize(vNormal);
    float diff = max(dot(N, normalize(uSunDir)), 0.0);
    FragColor = vec4(albedo * (0.05 + diff), 1.0);
}
