#version 460 core

layout(location = 0) in vec3 aPosition; // grila plana, la y = 0, centrata in origine

uniform mat4 uView;
uniform mat4 uProjection;
uniform float uWaterLevel;
uniform float uTime;
uniform int uWaveMode;          // 0 = plan, 1 = sinusoide, 2 = Gerstner
// Grila se muta odata cu camera (in pasi de o celula), ca apa sa para infinita.
uniform vec2 uGridOffset;

// Patru valuri: directie (xy) in plan, lungime de unda (z), abruptete / amplitudine relativa (w).
uniform vec4 uWaves[4];
uniform float uWaveScale = 1.0; // inmultitor pentru inaltimea tuturor valurilor

out vec3 vWorldPos;
out vec3 vNormal;
out vec4 vClipPos;

const float PI = 3.14159265;
const float G = 9.81;

void main()
{
    vec2 p = aPosition.xz + uGridOffset; // pozitia in lume, in planul apei
    vec3 offset = vec3(0.0);
    vec3 normal = vec3(0.0, 1.0, 0.0);

    // Pentru fiecare val: D = normalize(uWaves[i].xy), k = 2 * PI / lungime,
    // viteza c = sqrt(G / k) (apa adanca), faza f = k * (dot(D, p) - c * uTime).
    //
    // TODO (cerinta 2a, uWaveMode == 1): suma de sinusoide, y += A * sin(f) cu A = abruptete / k * uWaveScale.
    //   Normala din derivate: dy/dx = A * k * D.x * cos(f), dy/dz = A * k * D.y * cos(f),
    //   N = normalize(-dy/dx, 1, -dy/dz) (derivatele se aduna pentru toate valurile).
    //
    // TODO (cerinta 2b, uWaveMode == 2): valuri Gerstner, cu Q = abruptete * uWaveScale si a = Q / k:
    //   offset += (D.x * a * cos(f), a * sin(f), D.y * a * cos(f))
    //   tangenta (pornind de la (1, 0, 0)) += (-D.x * D.x * Q * sin(f), D.x * Q * cos(f), -D.x * D.y * Q * sin(f))
    //   binormala (pornind de la (0, 0, 1)) += (-D.x * D.y * Q * sin(f), D.y * Q * cos(f), -D.y * D.y * Q * sin(f))
    //   N = normalize(cross(binormala, tangenta))

    vWorldPos = vec3(p.x, uWaterLevel, p.y) + offset;
    vNormal = normal;
    vClipPos = uProjection * uView * vec4(vWorldPos, 1.0);
    gl_Position = vClipPos;
}
