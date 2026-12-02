#version 460 core

in vec3 vDirection;

uniform samplerCube uDay;
uniform samplerCube uNight;
uniform float uNightFactor; // 0 = zi, 1 = noapte

out vec4 FragColor;

void main()
{
    // TODO (cerinta 2): esantionati cubemap-ul de zi pe directia vDirection.
    // TODO (cerinta 6): amestecati cerul de zi cu cel de noapte dupa uNightFactor (functia mix).
    FragColor = vec4(normalize(vDirection) * 0.5 + 0.5, 1.0);
}
