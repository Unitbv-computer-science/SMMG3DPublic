#version 460 core

layout(location = 0) in vec3 aPosition;

uniform mat4 uView;       // matricea de vizualizare FARA translatie: mat4(mat3(view))
uniform mat4 uProjection;

out vec3 vDirection;

void main()
{
    vDirection = aPosition;
    vec4 pos = uProjection * uView * vec4(aPosition, 1.0);
    // z = w => dupa impartirea perspectiva adancimea este 1.0 (cel mai departe).
    gl_Position = pos.xyww;
}
