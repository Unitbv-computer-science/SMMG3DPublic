#version 460 core

layout(location = 0) in vec3 aPosition;
layout(location = 4) in vec4 aColor;

// TODO (cerinta 1): declarati 'uniform mat4 uModel' si inmultiti pozitia cu ea:
//   gl_Position = uModel * vec4(aPosition, 1.0);

out vec3 vColor;

void main()
{
    vColor = aColor.rgb;
    gl_Position = vec4(aPosition, 1.0);
}
