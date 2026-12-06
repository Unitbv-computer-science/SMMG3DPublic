# Genereaza resources/models/drona (CC0): drona cu patru brate, elicea ei (separat, ca sa se poata roti), pasare
# (corp) si aripa de pasare (separat, ca sa bata din aripi), cu o textura comuna.
# Rulare: python tools/make_drones.py [folder]
# Dimensiunile sunt in metri; drona si pasarea au fata spre +Z, Y in sus.
import math, os, random, sys
from PIL import Image, ImageDraw, ImageFilter

random.seed(21)
OUT = sys.argv[1] if len(sys.argv) > 1 else 'resources/models/drona'
os.makedirs(OUT, exist_ok=True)
W = 256
img = Image.new('RGB', (W, W))
d = ImageDraw.Draw(img)

def noise_fill(box, base, amp):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            n = random.uniform(-amp, amp)
            img.putpixel((x, y), tuple(max(0, min(255, int(c + n))) for c in base))

SHELL = (0, 0, 128, 128)      # carcasa alba cu o dunga portocalie si camera
noise_fill(SHELL, (225, 228, 232), 5)
d.rectangle((0, 56, 127, 72), fill=(240, 120, 30))
d.ellipse((44, 90, 84, 124), fill=(20, 20, 25))
d.ellipse((56, 100, 72, 116), fill=(60, 90, 140))
ARM = (128, 0, 256, 64)       # brate gri inchis, carbon
noise_fill(ARM, (55, 58, 62), 6)
for x in range(128, 256, 8):
    d.line((x, 0, x + 64, 64), fill=(70, 73, 78))
PROP = (128, 64, 256, 128)    # elice neagra cu varfuri rosii
d.rectangle(PROP, fill=(25, 25, 28))
d.rectangle((236, 64, 255, 127), fill=(210, 40, 40))
LED_G = (0, 128, 16, 144)
d.rectangle(LED_G, fill=(40, 240, 90))
LED_R = (16, 128, 32, 144)
d.rectangle(LED_R, fill=(250, 50, 40))
FEATHER = (0, 160, 128, 256)  # pene gri-maronii, cu dungi
noise_fill(FEATHER, (120, 104, 88), 10)
for y in range(166, 256, 10):
    d.line((0, y, 127, y - 6), fill=(90, 78, 66), width=2)
WING = (128, 160, 256, 256)   # aripa: pene inchise la varf
noise_fill(WING, (100, 92, 84), 10)
d.rectangle((224, 160, 255, 255), fill=(40, 38, 36))
for x in range(128, 256, 12):
    d.line((x, 160, x, 255), fill=(70, 64, 58))
BEAK = (32, 128, 48, 144)
d.rectangle(BEAK, fill=(235, 180, 40))
img = img.filter(ImageFilter.SMOOTH)
img.save(os.path.join(OUT, 'drona.png'))

def uv(rect):
    x0, y0, x1, y1 = rect
    e = 1.0
    return ((x0 + e) / W, 1 - (y1 - e) / W, (x1 - e) / W, 1 - (y0 + e) / W)

class Obj:
    def __init__(self):
        self.V, self.T, self.N, self.F = [], [], [], []

    def poly(self, pts, rect, tex=None):
        # poligon convex plan; normala din primele trei varfuri (ordine trigonometrica privita din afara)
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

    def box(self, c, s, rect, rot=0.0):
        cx, cy, cz = c
        sx, sy, sz = [k / 2 for k in s]
        cr, sr = math.cos(rot), math.sin(rot)

        def P(a, b, e):  # rotatie in jurul lui Y
            x, y, z = a * sx, b * sy, e * sz
            return (cx + x * cr + z * sr, cy + y, cz - x * sr + z * cr)
        faces = [[(1, -1, 1), (1, -1, -1), (1, 1, -1), (1, 1, 1)], [(-1, -1, -1), (-1, -1, 1), (-1, 1, 1), (-1, 1, -1)],
                 [(-1, 1, 1), (1, 1, 1), (1, 1, -1), (-1, 1, -1)], [(-1, -1, -1), (1, -1, -1), (1, -1, 1), (-1, -1, 1)],
                 [(-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)], [(1, -1, -1), (-1, -1, -1), (-1, 1, -1), (1, 1, -1)]]
        for q in faces:
            self.poly([P(*p) for p in q], rect, [(0, 0), (1, 0), (1, 1), (0, 1)])

    def save(self, name):
        with open(os.path.join(OUT, name + '.obj'), 'w') as f:
            f.write('# %s - generat cu tools/make_drones.py (CC0)\nmtllib drona.mtl\nusemtl drona\n' % name)
            for v in self.V:
                f.write('v %.4f %.4f %.4f\n' % v)
            for t in self.T:
                f.write('vt %.4f %.4f\n' % t)
            for n in self.N:
                f.write('vn %.4f %.4f %.4f\n' % n)
            for face in self.F:
                f.write('f ' + ' '.join('%d/%d/%d' % x for x in face) + '\n')

with open(os.path.join(OUT, 'drona.mtl'), 'w') as f:
    f.write('newmtl drona\nKd 1 1 1\nKs 0.4 0.4 0.4\nNs 48\nmap_Kd drona.png\n')

# Drona: corp 0,32 x 0,12 x 0,42 m, patru brate in X, motoare, picioare, leduri (verde in fata, rosu in spate).
drone = Obj()
drone.box((0, 0.0, 0), (0.32, 0.12, 0.42), SHELL)
drone.box((0, 0.08, -0.02), (0.22, 0.05, 0.28), SHELL)
for k in range(4):
    a = math.radians(45 + 90 * k)
    x, z = 0.36 * math.sin(a), 0.36 * math.cos(a)
    drone.box((x / 2, 0.0, z / 2), (0.05, 0.035, 0.5), ARM, rot=a)
    drone.box((x, 0.03, z), (0.07, 0.07, 0.07), ARM)
    drone.box((x, -0.12, z), (0.025, 0.2, 0.025), ARM)
drone.box((0, 0.0, 0.215), (0.06, 0.03, 0.01), LED_G)
drone.box((0, 0.0, -0.215), (0.06, 0.03, 0.01), LED_R)
drone.save('drona')

# Elicea: doua pale subtiri, centrata in origine (se pune deasupra fiecarui motor: (+-0,255, 0,075, +-0,255)).
prop = Obj()
for rot in (0.0, math.pi / 2):
    prop.box((0, 0, 0), (0.025, 0.006, 0.26), PROP, rot=rot + 0.3)
prop.save('elice')

# Pasare: corp alungit (0,5 m), cap, cioc, coada. Aripa separata: radacina in origine, intinsa spre +X.
bird = Obj()
bird.box((0, 0, 0), (0.12, 0.11, 0.36), FEATHER)
bird.box((0, 0.04, 0.22), (0.09, 0.09, 0.1), FEATHER)
bird.box((0, 0.03, 0.3), (0.03, 0.03, 0.07), BEAK)
bird.box((0, 0.01, -0.24), (0.14, 0.02, 0.14), WING)
bird.save('pasare')
wing = Obj()
wing.poly([(0.0, 0.0, 0.1), (0.0, 0.0, -0.08), (0.42, 0.0, -0.12), (0.5, 0.0, 0.02)], WING, [(0, 0), (0, 1), (1, 1), (1, 0)])
wing.poly([(0.5, 0.0, 0.02), (0.42, 0.0, -0.12), (0.0, 0.0, -0.08), (0.0, 0.0, 0.1)], WING, [(1, 0), (1, 1), (0, 1), (0, 0)])
wing.save('aripa')
print('ok')
