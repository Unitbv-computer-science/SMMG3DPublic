#version 460 core

in vec2 vTexCoords;

uniform sampler2D uScene;
uniform int uEffect;        // 0 = nimic, 1 = inversare, 2 = tonuri de gri, 3 = accentuare, 4 = blur, 5 = contur
uniform bool uVignette;
uniform float uTime;

out vec4 FragColor;

// Aplica un nucleu 3x3 (convolutie) in jurul pixelului curent.
vec3 Kernel(float k[9])
{
    vec2 texel = 1.0 / vec2(textureSize(uScene, 0));
    vec3 sum = vec3(0.0);
    for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
            sum += k[(y + 1) * 3 + (x + 1)] * texture(uScene, vTexCoords + vec2(x, y) * texel).rgb;
        }
    }
    return sum;
}

void main()
{
    vec3 color = texture(uScene, vTexCoords).rgb;

    // TODO (cerinta 5): efectele, dupa uEffect:
    //  1 = inversare (1 - culoare)
    //  2 = tonuri de gri: luminanta dot(culoare, vec3(0.2126, 0.7152, 0.0722))
    //  3 = accentuare (sharpen): nucleul -1 -1 -1 / -1 9 -1 / -1 -1 -1
    //  4 = blur: nucleul 1 2 1 / 2 4 2 / 1 2 1, impartit la 16
    //  5 = contur (Laplace): nucleul 1 1 1 / 1 -8 1 / 1 1 1
    // si vigneta (uVignette): culoarea scade lin spre marginile ecranului.
    FragColor = vec4(color, 1.0);
}
