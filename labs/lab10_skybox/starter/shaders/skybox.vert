#version 460 core

layout(location = 0) in vec3 aPosition;

uniform mat4 uView;       // matricea de vizualizare FARA translatie
uniform mat4 uProjection;

out vec3 vDirection;

void main()
{
    // Pozitia varfului cubului (centrat in origine) este chiar directia folosita pentru cubemap.
    vDirection = aPosition;
    vec4 clip = uProjection * uView * vec4(aPosition, 1.0);

    // TODO (cerinta 2): skybox-ul trebuie sa fie mereu cel mai indepartat obiect.
    // Alegeti componenta z astfel incat dupa impartirea perspectiva (z / w) adancimea sa fie 1.0.
    gl_Position = clip;
}
