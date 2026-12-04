#version 460 core
in vec2 vNdc;

uniform mat4 uInvViewProj; // inversa (proiectie * rotatia camerei)
uniform vec3 uSunDir;
uniform vec3 uMoonDir;
uniform vec3 uZenith;
uniform vec3 uHorizon;
uniform float uStars;
uniform float uTime;

out vec4 FragColor;

float Hash(vec3 p)
{
    p = fract(p * 0.3183099 + 0.1);
    p *= 17.0;
    return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}

void main()
{
    vec4 world = uInvViewProj * vec4(vNdc, 1.0, 1.0);
    vec3 dir = normalize(world.xyz / world.w);

    // Gradient: orizont -> zenit, iar sub orizont o culoare mai inchisa.
    float h = dir.y;
    vec3 color = mix(uHorizon, uZenith, pow(clamp(h, 0.0, 1.0), 0.55));
    if (h < 0.0) {
        color = mix(uHorizon, uHorizon * 0.35, clamp(-h * 3.0, 0.0, 1.0));
    }

    // Soarele: disc + halou; mai mare si mai rosu langa orizont.
    float sunDot = dot(dir, normalize(uSunDir));
    float sunUp = smoothstep(-0.08, 0.05, uSunDir.y);
    vec3 sunTint = mix(vec3(1.0, 0.5, 0.25), vec3(1.0, 0.96, 0.88), smoothstep(0.0, 0.4, uSunDir.y));
    color += sunTint * (pow(max(sunDot, 0.0), 600.0) * 4.0 + pow(max(sunDot, 0.0), 12.0) * 0.35) * sunUp;

    // Stele: celule pe sfera cerului, cateva aprinse, cu sclipire.
    if (uStars > 0.0 && h > -0.05) {
        vec3 cell = floor(dir * 220.0);
        float r = Hash(cell);
        if (r > 0.9965) {
            vec3 center = (cell + 0.5) / 220.0;
            float d = length(dir - normalize(center)) * 220.0;
            float twinkle = 0.75 + 0.25 * sin(uTime * (2.0 + 6.0 * Hash(cell + 3.1)) + r * 40.0);
            color += vec3(1.0, 0.97, 0.9) * smoothstep(0.6, 0.0, d) * uStars * twinkle * clamp(h * 6.0 + 0.3, 0.0, 1.0);
        }
    }

    // Luna (vizibila noaptea).
    float moonDot = dot(dir, normalize(uMoonDir));
    float moon = smoothstep(0.99955, 0.99975, moonDot);
    color = mix(color, vec3(0.9, 0.92, 1.0), moon * uStars);
    color += vec3(0.15, 0.17, 0.25) * pow(max(moonDot, 0.0), 60.0) * uStars * 0.5;

    FragColor = vec4(color, 1.0);
}
