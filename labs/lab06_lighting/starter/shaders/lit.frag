#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;

uniform vec3 uObjectColor;
uniform vec3 uViewPos;

// Coeficientii de reflexie ai materialului (intre 0 si 1) si exponentul specular.
uniform float uKa;
uniform float uKd;
uniform float uKs;
uniform float uShininess;
uniform bool uBlinn;              // true = Blinn-Phong (vectorul median), false = Phong (vectorul reflectat)

// Lumina punctiforma (lampa).
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform bool uAttenuationOn;
uniform vec3 uAttenuation;        // constanta, liniara, patratica

// Reflectorul (lanterna tinuta de camera).
uniform bool uSpotOn;
uniform vec3 uSpotPos;
uniform vec3 uSpotDir;
uniform float uSpotInner;         // cosinusul unghiului interior
uniform float uSpotOuter;         // cosinusul unghiului exterior
uniform vec3 uSpotColor;

out vec4 FragColor;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 L = normalize(uLightPos - vWorldPos);

    // TODO (cerinta 1): componenta ambientala = uKa * uLightColor * uObjectColor.
    // TODO (cerinta 2): componenta difuza = uKd * max(dot(N, L), 0) * uLightColor * uObjectColor.
    // TODO (cerinta 3): componenta speculara = uKs * spec * uLightColor, unde
    //   Phong:       spec = pow(max(dot(V, reflect(-L, N)), 0), uShininess)
    //   Blinn-Phong: spec = pow(max(dot(N, normalize(L + V)), 0), uShininess)
    //   (doar unde fata este luminata, adica dot(N, L) > 0).
    // TODO (cerinta 5): inmultiti difuza si speculara lampii cu atenuarea
    //   1 / (c + l * d + q * d * d), d = distanta pana la lampa, daca uAttenuationOn.
    // TODO (cerinta 6): reflectorul, daca uSpotOn: theta = dot(-L_spot, normalize(uSpotDir)),
    //   intensitatea = clamp((theta - uSpotOuter) / (uSpotInner - uSpotOuter), 0, 1).
    //   Sfat: scrieti o functie care intoarce difuza + speculara pentru o directie L si o culoare.
    vec3 color = uObjectColor;

    FragColor = vec4(color, 1.0);
}
