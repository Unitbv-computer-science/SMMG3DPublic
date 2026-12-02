#version 460 core

// TODO (cerinta 1): primiti culoarea interpolata din vertex shader ('in vec3 vColor').

out vec4 FragColor;

void main()
{
    // TODO (cerinta 1): folositi culoarea primita in locul culorii albe.
    FragColor = vec4(1.0, 1.0, 1.0, 1.0);
}
