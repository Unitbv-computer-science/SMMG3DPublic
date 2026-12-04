#version 460 core
in vec3 vWorldPos;
in vec3 vNormal;

uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform vec3 uAmbient;

out vec4 FragColor;

void main()
{
    // TODO (cerinta 2 si 3): culoarea dupa altitudine (vWorldPos.y), cu pragurile si culorile primite ca uniforme.
    vec3 albedo = vec3(0.6);

    // TODO (cerinta 1): iluminare difuza cu normala si directia soarelui.
    FragColor = vec4(albedo * (uAmbient + uLightColor * 0.5), 1.0);
}
