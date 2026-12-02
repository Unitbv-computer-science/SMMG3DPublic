#version 460 core

// TODO (cerinta 1): declarati atributele varfului.
//   location = 0 -> pozitia (vec3)
//   location = 1 -> culoarea (vec3)
layout(location = 0) in vec3 aPosition;

// TODO (cerinta 1): declarati o iesire 'out vec3 vColor' si copiati culoarea in ea.

// TODO (cerinta 3): adaugati 'uniform float uPointSize' si setati gl_PointSize.

void main()
{
    gl_Position = vec4(aPosition, 1.0);
}
