# Genereaza resources/models/depozit (CC0): raft, robot, cutie, palet si banda transportoare, cu o textura comuna.
# Rulare: python tools/make_warehouse.py [folder]
# Dimensiunile sunt in metri, cu baza la y = 0. Robotul are fata spre +Z.
import math, os, random, sys
from PIL import Image, ImageDraw, ImageFilter

random.seed(22)
OUT = sys.argv[1] if len(sys.argv) > 1 else 'resources/models/depozit'
os.makedirs(OUT, exist_ok=True)

# ---------------------------------------------------------------- textura atlas 512 x 512
W = 512
img = Image.new('RGB', (W, W))
d = ImageDraw.Draw(img)

def noise_fill(box, base, amp):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            n = random.uniform(-amp, amp)
            img.putpixel((x, y), tuple(max(0, min(255, int(c + n))) for c in base))

# carton (0..256, 0..256) cu banda adeziva pe mijloc si o eticheta
CARTON = (0, 0, 256, 256)
noise_fill(CARTON, (176, 132, 82), 10)
d.rectangle((0, 112, 255, 144), fill=(196, 160, 104))
d.rectangle((150, 30, 230, 80), fill=(235, 235, 228))
for k in range(4):
    d.line((158, 40 + k * 10, 222, 40 + k * 10), fill=(60, 60, 60), width=2)
# metal portocaliu (256..512, 0..128): grinzile raftului
ORANGE = (256, 0, 512, 128)
noise_fill(ORANGE, (226, 110, 28), 8)
# metal albastru (256..512, 128..256): stalpii raftului, cu gauri
BLUE = (256, 128, 512, 256)
noise_fill(BLUE, (36, 74, 150), 8)
for y in range(136, 256, 16):
    for x in (300, 380, 460):
        d.rectangle((x, y, x + 5, y + 8), fill=(15, 25, 50))
# dungi galben-negru (0..256, 256..384): laturile robotului
STRIPES = (0, 256, 256, 384)
d.rectangle(STRIPES, fill=(240, 196, 20))
for k in range(-128, 256, 32):
    d.polygon([(k, 384), (k + 16, 384), (k + 144, 256), (k + 128, 256)], fill=(25, 25, 25))
# gri inchis (256..384, 256..384): capacul robotului, cauciucul rotilor
DARK = (256, 256, 384, 384)
noise_fill(DARK, (52, 54, 58), 6)
# placa de ridicare cu striatii (384..512, 256..384)
PLATE = (384, 256, 512, 384)
noise_fill(PLATE, (150, 152, 156), 6)
for y in range(262, 384, 10):
    d.line((388, y, 508, y), fill=(115, 117, 120), width=2)
# lemn (0..256, 384..512): paletul
WOOD = (0, 384, 256, 512)
for y in range(384, 512):
    for x in range(0, 256):
        g = 18 * math.sin(x * 0.09 + 3 * math.sin(y * 0.05)) + random.uniform(-6, 6)
        img.putpixel((x, y), (int(170 + g), int(128 + g * 0.8), int(80 + g * 0.5)))
# banda transportoare (256..512, 384..512): role gri pe fundal inchis
BELT = (256, 384, 496, 512)
d.rectangle(BELT, fill=(40, 40, 44))
for x in range(256, 512, 16):
    d.rectangle((x + 2, 388, x + 12, 508), fill=(150, 150, 155))
    d.line((x + 7, 388, x + 7, 508), fill=(200, 200, 205))
img = img.filter(ImageFilter.SMOOTH)
# ledul verde de stare al robotului, langa banda
d = ImageDraw.Draw(img)
LED = (498, 388, 510, 400)
d.rectangle(LED, fill=(60, 230, 90))
img.save(os.path.join(OUT, 'depozit.png'))

def uv(rect):
    x0, y0, x1, y1 = rect
    e = 1.5
    return ((x0 + e) / W, 1 - (y1 - e) / W, (x1 - e) / W, 1 - (y0 + e) / W)

# ---------------------------------------------------------------- geometrie OBJ
class Obj:
    def __init__(self):
        self.V, self.T, self.N, self.F = [], [], [], []

    def quad(self, pts, n, rect):
        u0, v0, u1, v1 = uv(rect)
        self.N.append(n)
        ni = len(self.N)
        idx = []
        for k, p in enumerate(pts):
            self.V.append(p)
            self.T.append([(u0, v0), (u1, v0), (u1, v1), (u0, v1)][k])
            idx.append(len(self.V))
        self.F.append([(i, i, ni) for i in idx])

    def box(self, c, s, rect, top=None):
        cx, cy, cz = c
        sx, sy, sz = [k / 2 for k in s]
        faces = [((1, 0, 0), [(1, -1, 1), (1, -1, -1), (1, 1, -1), (1, 1, 1)]),
                 ((-1, 0, 0), [(-1, -1, -1), (-1, -1, 1), (-1, 1, 1), (-1, 1, -1)]),
                 ((0, 1, 0), [(-1, 1, 1), (1, 1, 1), (1, 1, -1), (-1, 1, -1)]),
                 ((0, -1, 0), [(-1, -1, -1), (1, -1, -1), (1, -1, 1), (-1, -1, 1)]),
                 ((0, 0, 1), [(-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)]),
                 ((0, 0, -1), [(1, -1, -1), (-1, -1, -1), (-1, 1, -1), (1, 1, -1)])]
        for n, q in faces:
            r = top if (top and n == (0, 1, 0)) else rect
            self.quad([(cx + a * sx, cy + b * sy, cz + e * sz) for a, b, e in q], n, r)

    def cylinder(self, c, radius, height, rect, axis='y', seg=20):
        cx, cy, cz = c
        u0, v0, u1, v1 = uv(rect)

        def P(a, h):
            x, z = radius * math.cos(a), radius * math.sin(a)
            if axis == 'y':
                return (cx + x, cy + h, cz + z), (math.cos(a), 0, math.sin(a))
            return (cx + h, cy + x, cz + z), (0, math.cos(a), math.sin(a))  # axa X (roti)
        for k in range(seg):
            a0, a1 = 2 * math.pi * k / seg, 2 * math.pi * (k + 1) / seg
            (p0, n0), (p1, n1) = P(a0, -height / 2), P(a1, -height / 2)
            (p2, _), (p3, _) = P(a1, height / 2), P(a0, height / 2)
            self.N.append(n0); i0 = len(self.N)
            self.N.append(n1); i1 = len(self.N)
            base = len(self.V)
            self.V += [p0, p1, p2, p3]
            uu0, uu1 = u0 + (u1 - u0) * k / seg, u0 + (u1 - u0) * (k + 1) / seg
            self.T += [(uu0, v0), (uu1, v0), (uu1, v1), (uu0, v1)]
            quad = [(base + 1, base + 1, i0), (base + 2, base + 2, i1), (base + 3, base + 3, i1), (base + 4, base + 4, i0)]
            self.F.append(quad[::-1] if axis == 'y' else quad)  # varfurile in sens trigonometric, privite din afara
        # capace
        for side in (-1, 1):
            n = (0, side, 0) if axis == 'y' else (side, 0, 0)
            self.N.append(n); ni = len(self.N)
            center = (cx, cy + side * height / 2, cz) if axis == 'y' else (cx + side * height / 2, cy, cz)
            self.V.append(center); self.T.append(((u0 + u1) / 2, (v0 + v1) / 2)); ci = len(self.V)
            for k in range(seg):
                a0, a1 = 2 * math.pi * k / seg, 2 * math.pi * (k + 1) / seg
                (p0, _), (p1, _) = P(a0, side * height / 2), P(a1, side * height / 2)
                self.V += [p0, p1]
                self.T += [(u0 + (u1 - u0) * (0.5 + 0.5 * math.cos(a0)), v0 + (v1 - v0) * (0.5 + 0.5 * math.sin(a0))),
                           (u0 + (u1 - u0) * (0.5 + 0.5 * math.cos(a1)), v0 + (v1 - v0) * (0.5 + 0.5 * math.sin(a1)))]
                a, b = len(self.V) - 1, len(self.V)
                tri = [(ci, ci, ni), (a, a, ni), (b, b, ni)]
                # ordinea varfurilor dupa normala (fata spre exterior)
                outward = side > 0 if axis == 'y' else side < 0
                self.F.append(tri if not outward else [tri[0], tri[2], tri[1]])

    def save(self, name):
        with open(os.path.join(OUT, name + '.obj'), 'w') as f:
            f.write('# %s - generat cu tools/make_warehouse.py (CC0)\nmtllib depozit.mtl\nusemtl depozit\n' % name)
            for v in self.V:
                f.write('v %.4f %.4f %.4f\n' % v)
            for t in self.T:
                f.write('vt %.4f %.4f\n' % t)
            for n in self.N:
                f.write('vn %.4f %.4f %.4f\n' % n)
            for face in self.F:
                f.write('f ' + ' '.join('%d/%d/%d' % x for x in face) + '\n')

with open(os.path.join(OUT, 'depozit.mtl'), 'w') as f:
    f.write('newmtl depozit\nKd 1 1 1\nKs 0.3 0.3 0.3\nNs 32\nmap_Kd depozit.png\n')

# Raft: 2,7 m latime (x), 1,1 m adancime (z), 3 m inaltime; 4 niveluri (0,1 / 0,8 / 1,5 / 2,2 m).
rack = Obj()
for sx in (-1, 1):
    for sz in (-1, 1):
        rack.box((sx * 1.3, 1.5, sz * 0.5), (0.08, 3.0, 0.08), BLUE)
    rack.box((sx * 1.3, 0.05, 0.0), (0.08, 0.06, 1.0), BLUE)
for y in (0.1, 0.8, 1.5, 2.2, 2.9):
    for sz in (-1, 1):
        rack.box((0.0, y, sz * 0.5), (2.52, 0.1, 0.06), ORANGE)
    if y < 2.8:
        rack.box((0.0, y + 0.02, 0.0), (2.5, 0.03, 0.96), PLATE)
rack.save('raft')

# Robot autonom (AGV): sasiu cu dungi, capac, placa de ridicare, 4 roti; 0,9 x 0,35 x 1,1 m.
robot = Obj()
robot.box((0.0, 0.2, 0.0), (0.86, 0.26, 1.06), STRIPES, top=DARK)
robot.box((0.0, 0.34, -0.35), (0.6, 0.04, 0.2), DARK)
robot.box((0.0, 0.36, 0.48), (0.12, 0.03, 0.06), LED)  # led de stare in fata
robot.cylinder((0.0, 0.35, 0.05), 0.34, 0.04, PLATE)
for sx in (-1, 1):
    for sz in (-1, 1):
        robot.cylinder((sx * 0.4, 0.09, sz * 0.36), 0.09, 0.08, DARK, axis='x')
robot.save('robot')

# Cutie de carton 0,5 m.
box = Obj()
box.box((0.0, 0.25, 0.0), (0.5, 0.5, 0.5), CARTON)
box.save('cutie')

# Palet 1,2 x 0,15 x 1,0 m.
pallet = Obj()
for x in (-0.5, 0.0, 0.5):
    pallet.box((x, 0.05, 0.0), (0.12, 0.1, 1.0), WOOD)
for z in (-0.42, -0.14, 0.14, 0.42):
    pallet.box((0.0, 0.125, z), (1.2, 0.05, 0.14), WOOD)
pallet.save('palet')

# Banda transportoare a unei statii: 1,2 x 0,8 x 3 m, cu picioare.
belt = Obj()
belt.box((0.0, 0.75, 0.0), (1.2, 0.1, 3.0), BLUE, top=BELT)
for sx in (-1, 1):
    for z in (-1.3, 0.0, 1.3):
        belt.box((sx * 0.5, 0.35, z), (0.08, 0.7, 0.08), BLUE)
    belt.box((sx * 0.62, 0.85, 0.0), (0.05, 0.12, 3.0), ORANGE)
belt.save('banda')
print('ok')
