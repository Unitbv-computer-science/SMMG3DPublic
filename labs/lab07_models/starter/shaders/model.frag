#version 460 core

in vec3 vWorldPos;
in vec2 vTexCoords;
in mat3 vTBN;

// Materialul, completat automat de smmg::Model::Draw (vezi Model.h).
struct Material {
    sampler2D diffuse;
    sampler2D specular;
    sampler2D normal;
    bool hasDiffuse;
    bool hasSpecular;
    bool hasNormal;
    vec3 diffuseColor;
    vec3 specularColor;
    float shininess;
};
uniform Material material;

uniform vec2 uTiling = vec2(1.0);
uniform bool uUseNormalMap = true;
uniform vec3 uLightDir = normalize(vec3(-0.4, -1.0, -0.5)); // directia in care merge lumina
uniform vec3 uViewPos;

out vec4 FragColor;

void main()
{
    vec2 uv = vTexCoords * uTiling;

    // TODO (cerinta 1): culoarea vine din material: textura material.diffuse daca material.hasDiffuse,
    // altfel material.diffuseColor (culoarea Kd din fisierul .mtl).
    vec3 albedo = vec3(0.7);

    vec3 N = normalize(vTBN[2]);
    // TODO (cerinta 5): daca material.hasNormal si uUseNormalMap, normala vine din harta de normale:
    // valoarea din textura (intre 0 si 1) devine un vector intre -1 si 1, apoi se trece din spatiul
    // tangent in spatiul lumii cu vTBN.

    vec3 L = normalize(-uLightDir);
    float diff = max(dot(N, L), 0.0);
    // TODO (cerinta 1): adaugati componenta speculara Blinn-Phong cu material.shininess si
    // material.specularColor (sau textura material.specular).
    vec3 color = albedo * (0.25 + 0.75 * diff);
    FragColor = vec4(color, 1.0);
}
