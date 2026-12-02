#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;

uniform samplerCube uDay;
uniform samplerCube uNight;
uniform float uNightFactor;
uniform vec3 uCameraPos;
uniform int uMode;          // 0 = reflexie, 1 = refractie, 2 = Fresnel
uniform float uIor;         // indicele de refractie al materialului (apa 1.33, sticla 1.52, diamant 2.42)

out vec4 FragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 I = normalize(vWorldPos - uCameraPos); // directia de la camera spre fragment

    // TODO (cerinta 3): reflexie - esantionati cerul pe directia reflect(I, N).
    // TODO (cerinta 4): refractie - directia refract(I, N, 1.0 / uIor) (raza trece din aer in material).
    // TODO (cerinta 5): Fresnel (Schlick): F0 = ((n - 1) / (n + 1))^2,
    //                   F = F0 + (1 - F0) * (1 - cos(theta))^5, cu cos(theta) = dot(-I, N);
    //                   culoarea = mix(refractie, reflexie, F).
    // TODO (cerinta 6): cerul este mix(zi, noapte, uNightFactor), la fel ca in skybox.frag.

    // Temporar: o lumina difuza simpla, ca obiectele sa fie vizibile.
    float diffuse = max(dot(N, normalize(vec3(0.4, 1.0, 0.6))), 0.0);
    FragColor = vec4(vec3(0.2 + 0.7 * diffuse), 1.0);
}
