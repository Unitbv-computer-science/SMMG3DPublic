#version 460 core

uniform vec3 uColor = vec3(1.0, 0.65, 0.0);
out vec4 FragColor;

void main()
{
    FragColor = vec4(uColor, 1.0);
}
