#version 460 core

in vec3 vDirection;

uniform samplerCube uSkybox;

out vec4 FragColor;

void main()
{
    FragColor = texture(uSkybox, vDirection);
}
