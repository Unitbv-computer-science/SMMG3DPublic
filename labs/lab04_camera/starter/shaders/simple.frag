#version 460 core

in vec3 vNormal;

uniform vec3 uColor;

out vec4 FragColor;

void main()
{
    // O lumina fixa, doar ca fetele cubului sa se distinga (iluminarea vine in laboratorul 6).
    float light = 0.45 + 0.55 * max(dot(normalize(vNormal), normalize(vec3(0.4, 1.0, 0.7))), 0.0);
    FragColor = vec4(uColor * light, 1.0);
}
