# Genereaza resources/models/lupta (CC0): infanterist (scut si sulita), arcas (arc si tolba), calaret (cal cu
# valtrap si cavaler cu lance) si steag, fiecare in doua variante de culoare (rosu si albastru), plus o sageata.
# Toate folosesc aceeasi textura (lupta.png), ca sa se poata desena instantiat cu un singur material.
# Rulare: python tools/make_soldiers.py [folder]
# Dimensiunile sunt in metri; originea este la picioare, fata spre +Z, Y in sus.
import math, os, random, sys
from PIL import Image, ImageDraw, ImageFilter

random.seed(23)
OUT = sys.argv[1] if len(sys.argv) > 1 else 'resources/models/lupta'
os.makedirs(OUT, exist_ok=True)
W = 256
img = Image.new('RGB', (W, W), (128, 128, 128))
d = ImageDraw.Draw(img)

def noise_fill(box, base, amp):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            n = random.uniform(-amp, amp)
            img.putpixel((x, y), tuple(max(0, min(255, int(c + n))) for c in base))

SKIN = (0, 0, 32, 32)
noise_fill(SKIN, (214, 172, 140), 6)
METAL = (32, 0, 64, 32)
noise_fill(METAL, (165, 170, 180), 14)
WOOD = (64, 0, 96, 32)
noise_fill(WOOD, (118, 82, 48), 8)
for y in range(0, 32, 4):
    d.line((64, y, 95, y + 1), fill=(96, 64, 36))
LEATHER = (96, 0, 128, 32)
noise_fill(LEATHER, (92, 60, 34), 8)
PANTS = (128, 0, 160, 32)
noise_fill(PANTS, (84, 74, 62), 8)
DARK = (160, 0, 192, 32)
noise_fill(DARK, (34, 30, 27), 5)
HORSE = (0, 32, 64, 64)
noise_fill(HORSE, (122, 84, 54), 10)
MANE = (64, 32, 96, 64)
noise_fill(MANE, (40, 30, 22), 6)
WHITE = (96, 32, 128, 64)
noise_fill(WHITE, (232, 226, 212), 6)

TEAMS = {
    'rosu': dict(cloth=(0, 64, 64, 96), clothc=(168, 34, 30), shield=(0, 96, 64, 160), banner=(128, 64, 192, 128),
                 main=(176, 30, 28), sign=(236, 196, 60)),
    'albastru': dict(cloth=(64, 64, 128, 96), clothc=(36, 64, 150), shield=(64, 96, 128, 160), banner=(192, 64, 256, 128),
                     main=(34, 62, 156), sign=(240, 240, 235)),
}
for t in TEAMS.values():
    noise_fill(t['cloth'], t['clothc'], 10)
    x0, y0, x1, y1 = t['shield']
    noise_fill(t['shield'], t['main'], 8)
    d.rectangle((x0, y0, x1 - 1, y1 - 1), outline=(70, 60, 50), width=3)
    cx, cy = (x0 + x1) // 2, (y0 + y1) // 2
    d.rectangle((cx - 5, y0 + 8, cx + 5, y1 - 8), fill=t['sign'])     # cruce / dunga
    d.rectangle((x0 + 8, cy - 5, x1 - 8, cy + 5), fill=t['sign'])
    d.ellipse((cx - 6, cy - 6, cx + 6, cy + 6), fill=(150, 150, 160))  # umbo metalic
    x0, y0, x1, y1 = t['banner']
    noise_fill(t['banner'], t['main'], 6)
    d.rectangle((x0, y0 + 4, x1 - 1, y0 + 9), fill=t['sign'])
    d.rectangle((x0, y1 - 10, x1 - 1, y1 - 5), fill=t['sign'])
    d.polygon([((x0 + x1) // 2, y0 + 16), (x1 - 18, (y0 + y1) // 2), ((x0 + x1) // 2, y1 - 16),
               (x0 + 18, (y0 + y1) // 2)], fill=t['sign'])
img = img.filter(ImageFilter.SMOOTH)
img.save(os.path.join(OUT, 'lupta.png'))

def uv(rect):
    x0, y0, x1, y1 = rect
    e = 1.0
    return ((x0 + e) / W, 1 - (y1 - e) / W, (x1 - e) / W, 1 - (y0 + e) / W)

class Obj:
    def __init__(self):
        self.V, self.T, self.N, self.F = [], [], [], []

    def poly(self, pts, rect, tex=None):
        a, b, c = pts[0], pts[1], pts[2]
        u = [b[i] - a[i] for i in range(3)]
        v = [c[i] - a[i] for i in range(3)]
        n = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
        l = math.sqrt(sum(k * k for k in n)) or 1.0
        self.N.append(tuple(k / l for k in n))
        ni = len(self.N)
        u0, v0, u1, v1 = uv(rect)
        idx = []
        for k, p in enumerate(pts):
            self.V.append(p)
            t = tex[k] if tex else (0.5, 0.5)
            self.T.append((u0 + (u1 - u0) * t[0], v0 + (v1 - v0) * t[1]))
            idx.append(len(self.V))
        self.F.append([(i, i, ni) for i in idx])

    # cutie cu centrul c si dimensiunile s, rotita intai in jurul lui X (rx), apoi in jurul lui Y (ry), in grade
    def box(self, c, s, rect, rx=0.0, ry=0.0):
        cx, cy, cz = c
        sx, sy, sz = [k / 2 for k in s]
        ca, sa = math.cos(math.radians(rx)), math.sin(math.radians(rx))
        cb, sb = math.cos(math.radians(ry)), math.sin(math.radians(ry))

        def P(a, b, e):
            x, y, z = a * sx, b * sy, e * sz
            y, z = y * ca - z * sa, y * sa + z * ca
            x, z = x * cb + z * sb, -x * sb + z * cb
            return (cx + x, cy + y, cz + z)
        faces = [[(1, -1, 1), (1, -1, -1), (1, 1, -1), (1, 1, 1)], [(-1, -1, -1), (-1, -1, 1), (-1, 1, 1), (-1, 1, -1)],
                 [(-1, 1, 1), (1, 1, 1), (1, 1, -1), (-1, 1, -1)], [(-1, -1, -1), (1, -1, -1), (1, -1, 1), (-1, -1, 1)],
                 [(-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)], [(1, -1, -1), (-1, -1, -1), (-1, 1, -1), (1, 1, -1)]]
        for q in faces:
            self.poly([P(*p) for p in q], rect, [(0, 0), (1, 0), (1, 1), (0, 1)])

    def save(self, name):
        with open(os.path.join(OUT, name + '.obj'), 'w') as f:
            f.write('# %s - generat cu tools/make_soldiers.py (CC0)\nmtllib lupta.mtl\nusemtl lupta\n' % name)
            for v in self.V:
                f.write('v %.4f %.4f %.4f\n' % v)
            for t in self.T:
                f.write('vt %.4f %.4f\n' % t)
            for n in self.N:
                f.write('vn %.4f %.4f %.4f\n' % n)
            for face in self.F:
                f.write('f ' + ' '.join('%d/%d/%d' % x for x in face) + '\n')

with open(os.path.join(OUT, 'lupta.mtl'), 'w') as f:
    f.write('newmtl lupta\nKd 1 1 1\nKs 0.2 0.2 0.2\nNs 24\nmap_Kd lupta.png\n')

def body(o, t, y=0.0, helmet=True):
    # picioare, tunica, brate, cap; y = inaltimea talpilor
    for x in (-0.1, 0.1):
        o.box((x, y + 0.45, 0), (0.13, 0.8, 0.15), PANTS)
        o.box((x, y + 0.06, 0.03), (0.14, 0.12, 0.22), DARK)
    o.box((0, y + 0.84, 0), (0.46, 0.2, 0.3), t['cloth'])
    o.box((0, y + 1.17, 0), (0.42, 0.6, 0.26), t['cloth'])
    o.box((0, y + 0.93, 0), (0.44, 0.06, 0.28), LEATHER)
    for x in (-0.27, 0.27):
        o.box((x, y + 1.18, 0.02), (0.11, 0.52, 0.12), t['cloth'])
        o.box((x, y + 0.88, 0.05), (0.09, 0.1, 0.1), SKIN)
    o.box((0, y + 1.6, 0), (0.2, 0.23, 0.22), SKIN)
    if helmet:
        o.box((0, y + 1.73, -0.01), (0.24, 0.1, 0.26), METAL)
        o.box((0, y + 1.8, -0.01), (0.15, 0.07, 0.17), METAL)
        o.box((0, y + 1.6, 0.115), (0.03, 0.12, 0.02), METAL)   # aparatoarea nasului
    else:
        o.box((0, y + 1.74, -0.02), (0.23, 0.09, 0.25), t['cloth'])  # gluga
        o.box((0, y + 1.6, -0.1), (0.22, 0.24, 0.06), t['cloth'])

for team, t in TEAMS.items():
    inf = Obj()
    body(inf, t)
    inf.box((-0.33, 1.1, 0.2), (0.5, 0.72, 0.05), t['shield'], ry=10)
    inf.box((0.33, 1.25, 0.18), (0.04, 2.4, 0.04), WOOD, rx=6)
    inf.box((0.33, 2.44, 0.3), (0.06, 0.18, 0.025), METAL, rx=6)
    inf.save('infanterist_' + team)

    arc = Obj()
    body(arc, t, helmet=False)
    # arcul: trei segmente in fata mainii stangi, curbate spre spate
    arc.box((-0.3, 1.2, 0.28), (0.04, 0.5, 0.04), WOOD)
    arc.box((-0.3, 1.61, 0.22), (0.035, 0.38, 0.035), WOOD, rx=-22)
    arc.box((-0.3, 0.79, 0.22), (0.035, 0.38, 0.035), WOOD, rx=22)
    arc.box((-0.3, 1.2, 0.15), (0.008, 1.12, 0.008), WHITE)  # coarda
    arc.box((0.12, 1.25, -0.2), (0.12, 0.5, 0.12), LEATHER, rx=-15)
    for k in range(3):
        arc.box((0.1 + 0.03 * k, 1.56, -0.26), (0.02, 0.18, 0.02), WHITE, rx=-15)
    arc.save('arcas_' + team)

    cav = Obj()
    # calul: corp, gat, cap, picioare, coada, coama; valtrap in culoarea armatei
    cav.box((0, 1.25, 0), (0.55, 0.6, 1.5), HORSE)
    cav.box((0, 1.12, -0.05), (0.6, 0.38, 1.3), t['cloth'])
    cav.box((0, 1.68, 0.78), (0.28, 0.66, 0.34), HORSE, rx=35)
    cav.box((0, 1.78, 0.74), (0.06, 0.6, 0.2), MANE, rx=35)
    cav.box((0, 1.98, 1.08), (0.24, 0.26, 0.55), HORSE, rx=25)
    for x in (-0.07, 0.07):
        cav.box((x, 2.16, 0.95), (0.05, 0.12, 0.05), HORSE)
    for x in (-0.18, 0.18):
        for z in (-0.55, 0.55):
            cav.box((x, 0.5, z), (0.14, 0.9, 0.16), HORSE)
            cav.box((x, 0.05, z), (0.16, 0.1, 0.18), DARK)
    cav.box((0, 1.15, -0.82), (0.1, 0.65, 0.1), MANE, rx=-25)
    # cavalerul calare
    for x in (-0.3, 0.3):
        cav.box((x, 1.62, 0.12), (0.14, 0.14, 0.45), PANTS)
        cav.box((x, 1.32, 0.3), (0.13, 0.5, 0.14), PANTS)
        cav.box((x, 1.06, 0.33), (0.14, 0.1, 0.22), DARK)
    cav.box((0, 2.0, 0.0), (0.42, 0.62, 0.26), t['cloth'])
    cav.box((0, 1.74, 0.0), (0.44, 0.06, 0.28), LEATHER)
    for x in (-0.27, 0.27):
        cav.box((x, 2.02, 0.06), (0.11, 0.5, 0.12), t['cloth'])
    cav.box((0, 2.43, 0), (0.2, 0.23, 0.22), SKIN)
    cav.box((0, 2.56, -0.01), (0.24, 0.1, 0.26), METAL)
    cav.box((0, 2.63, -0.01), (0.15, 0.07, 0.17), METAL)
    cav.box((-0.34, 1.95, 0.12), (0.06, 0.6, 0.42), t['shield'])
    cav.box((0.34, 1.95, 0.9), (0.05, 0.05, 3.0), WOOD, rx=-8)
    cav.box((0.34, 2.17, 2.45), (0.06, 0.06, 0.22), METAL, rx=-8)
    cav.save('calaret_' + team)

    flag = Obj()
    flag.box((0, 2.2, 0), (0.07, 4.4, 0.07), WOOD)
    flag.box((0.45, 4.25, 0), (0.9, 0.05, 0.05), WOOD)
    flag.box((0.45, 3.85, 0), (0.85, 0.75, 0.02), t['banner'])
    flag.box((0, 4.45, 0), (0.1, 0.12, 0.1), METAL)
    flag.save('steag_' + team)

arrow = Obj()
arrow.box((0, 0, 0), (0.02, 0.02, 0.75), WOOD)
arrow.box((0, 0, 0.4), (0.035, 0.035, 0.08), METAL)
arrow.box((0, 0, -0.31), (0.1, 0.004, 0.12), WHITE)
arrow.box((0, 0, -0.31), (0.004, 0.1, 0.12), WHITE)
arrow.save('sageata')
print('ok')
