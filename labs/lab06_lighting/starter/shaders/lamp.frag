#version 460 core

uniform vec3 uLightColor;
out vec4 FragColor;

void main()
{
    // Lampa nu este luminata: are chiar culoarea luminii.
    FragColor = vec4(uLightColor, 1.0);
}
