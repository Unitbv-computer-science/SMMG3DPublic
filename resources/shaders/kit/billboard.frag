#version 460 core
in vec2 vUV;
in vec4 vColor;

uniform sampler2D uTexture;

out vec4 FragColor;

void main()
{
    vec4 t = texture(uTexture, vUV);
    FragColor = vec4(t.rgb * vColor.rgb, t.a * vColor.a);
    if (FragColor.a < 0.003) {
        discard;
    }
}
