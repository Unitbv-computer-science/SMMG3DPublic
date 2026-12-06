# Genereaza resursele pentru tema 24 (dialog), toate CC0:
#   resources/models/sat: sateni (hangiu, fierar, negustoreasa, strajer, batran), calatorul (jucatorul) si cateva
#                         obiecte (masa, butoi, banca, taraba), cu o textura comuna (sat.png);
#   resources/textures/dialog: cutia de dialog (9-slice), butonul (normal si apasat) si rama portretului;
#   resources/fonts/DejaVuSerif-ro.ttf: fontul DejaVu Serif redus la literele latine (cu diacriticele romanesti).
# Rulare: python tools/make_villagers.py (din radacina repository-ului). Pentru font trebuie fontTools si
# DejaVuSerif.ttf (de exemplu /usr/share/fonts/truetype/dejavu); daca lipsesc, fontul nu se regenereaza.
# Dimensiunile sunt in metri; originea este la picioare, fata spre +Z, Y in sus.
import math, os, random, shutil
from PIL import Image, ImageDraw, ImageFilter

random.seed(24)
MODELS = 'resources/models/sat'
UI = 'resources/textures/dialog'
FONTS = 'resources/fonts'
for d in (MODELS, UI, FONTS):
    os.makedirs(d, exist_ok=True)

W = 256
img = Image.new('RGB', (W, W), (128, 128, 128))
d = ImageDraw.Draw(img)

def noise_fill(box, base, amp):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            n = random.uniform(-amp, amp)
            img.putpixel((x, y), tuple(max(0, min(255, int(c + n))) for c in base))

def region(i, j, color, amp=8):
    r = (32 * i, 32 * j, 32 * i + 32, 32 * j + 32)
    noise_fill(r, color, amp)
    return r

SKIN = region(0, 0, (218, 176, 142), 5)
SKIN_OLD = region(1, 0, (200, 162, 136), 6)
EYE = region(2, 0, (30, 26, 24), 2)
LIPS = region(3, 0, (150, 72, 64), 4)
HAIR_DARK = region(4, 0, (52, 36, 24), 8)
HAIR_WHITE = region(5, 0, (226, 224, 218), 6)
HAIR_RED = region(6, 0, (140, 70, 30), 8)
BOOTS = region(7, 0, (40, 32, 26), 5)
SHIRT_WHITE = region(0, 1, (228, 222, 205), 6)
PANTS_BROWN = region(1, 1, (96, 70, 48), 8)
APRON = region(2, 1, (238, 234, 222), 5)
LEATHER = region(3, 1, (110, 72, 40), 10)
SHIRT_DARK = region(4, 1, (60, 58, 62), 8)
DRESS_GREEN = region(5, 1, (52, 110, 70), 10)
SCARF_RED = region(6, 1, (178, 40, 40), 8)
METAL = region(7, 1, (160, 164, 172), 14)
TABARD = region(0, 2, (150, 30, 34), 8)
CLOAK_BLUE = region(1, 2, (44, 70, 120), 10)
ROBE_GRAY = region(2, 2, (120, 116, 108), 10)
WOOD = region(3, 2, (128, 90, 54), 8)
WOOD_DARK = region(4, 2, (86, 58, 34), 8)
CLOTH_STRIPE = region(5, 2, (200, 180, 120), 6)
GOLD = region(6, 2, (210, 170, 60), 10)
BREAD = region(7, 2, (196, 140, 70), 10)
for x in range(160, 192, 8):  # dungi rosii pe panza tarabei
    d.rectangle((x, 64, x + 3, 95), fill=(170, 50, 40))
for y in range(64, 96, 5):    # fibra lemnului
    d.line((96, y, 127, y + 1), fill=(108, 74, 44))
    d.line((128, y, 159, y + 1), fill=(70, 46, 26))
img = img.filter(ImageFilter.SMOOTH)
img.save(os.path.join(MODELS, 'sat.png'))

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

    # cutie cu centrul c si dimensiunile s, rotita in jurul lui X (rx), apoi Z (rz), apoi Y (ry), in grade
    def box(self, c, s, rect, rx=0.0, ry=0.0, rz=0.0):
        cx, cy, cz = c
        sx, sy, sz = [k / 2 for k in s]
        ca, sa = math.cos(math.radians(rx)), math.sin(math.radians(rx))
        cb, sb = math.cos(math.radians(ry)), math.sin(math.radians(ry))
        cc, sc = math.cos(math.radians(rz)), math.sin(math.radians(rz))

        def P(a, b, e):
            x, y, z = a * sx, b * sy, e * sz
            y, z = y * ca - z * sa, y * sa + z * ca
            x, y = x * cc - y * sc, x * sc + y * cc
            x, z = x * cb + z * sb, -x * sb + z * cb
            return (cx + x, cy + y, cz + z)
        faces = [[(1, -1, 1), (1, -1, -1), (1, 1, -1), (1, 1, 1)], [(-1, -1, -1), (-1, -1, 1), (-1, 1, 1), (-1, 1, -1)],
                 [(-1, 1, 1), (1, 1, 1), (1, 1, -1), (-1, 1, -1)], [(-1, -1, -1), (1, -1, -1), (1, -1, 1), (-1, -1, 1)],
                 [(-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)], [(1, -1, -1), (-1, -1, -1), (-1, 1, -1), (1, 1, -1)]]
        for q in faces:
            self.poly([P(*p) for p in q], rect, [(0, 0), (1, 0), (1, 1), (0, 1)])

    def save(self, name):
        with open(os.path.join(MODELS, name + '.obj'), 'w') as f:
            f.write('# %s - generat cu tools/make_villagers.py (CC0)\nmtllib sat.mtl\nusemtl sat\n' % name)
            for v in self.V:
                f.write('v %.4f %.4f %.4f\n' % v)
            for t in self.T:
                f.write('vt %.4f %.4f\n' % t)
            for n in self.N:
                f.write('vn %.4f %.4f %.4f\n' % n)
            for face in self.F:
                f.write('f ' + ' '.join('%d/%d/%d' % x for x in face) + '\n')

with open(os.path.join(MODELS, 'sat.mtl'), 'w') as f:
    f.write('newmtl sat\nKd 1 1 1\nKs 0.15 0.15 0.15\nNs 16\nmap_Kd sat.png\n')

def person(shirt, pants, skin=SKIN, hair=HAIR_DARK, bald=False, beard=None, mustache=None, dress=None):
    o = Obj()
    if dress:
        o.box((0, 0.5, 0), (0.5, 0.96, 0.4), dress)
        o.box((0, 0.04, 0.05), (0.32, 0.08, 0.24), BOOTS)
    else:
        for x in (-0.1, 0.1):
            o.box((x, 0.47, 0), (0.13, 0.82, 0.15), pants)
            o.box((x, 0.06, 0.03), (0.14, 0.12, 0.22), BOOTS)
    o.box((0, 1.17, 0), (0.42, 0.62, 0.26), shirt)
    o.box((0, 0.88, 0), (0.44, 0.06, 0.28), LEATHER if not dress else dress)
    for x in (-0.27, 0.27):
        o.box((x, 1.18, 0.0), (0.11, 0.52, 0.12), shirt)
        o.box((x, 0.88, 0.02), (0.09, 0.1, 0.1), skin)
    o.box((0, 1.52, 0), (0.1, 0.06, 0.1), skin)  # gat
    o.box((0, 1.65, 0), (0.22, 0.25, 0.23), skin)
    # fata: ochi, sprancene, nas, gura
    for x in (-0.05, 0.05):
        o.box((x, 1.675, 0.117), (0.04, 0.025, 0.008), EYE)
        o.box((x, 1.71, 0.117), (0.06, 0.012, 0.008), hair if not bald else HAIR_DARK)
    o.box((0, 1.635, 0.125), (0.035, 0.06, 0.03), skin)
    o.box((0, 1.585, 0.117), (0.07, 0.014, 0.008), LIPS)
    if not bald:
        o.box((0, 1.79, -0.01), (0.24, 0.05, 0.25), hair)
        o.box((0, 1.69, -0.105), (0.24, 0.2, 0.05), hair)
        for x in (-0.115, 0.115):
            o.box((x, 1.72, -0.03), (0.02, 0.12, 0.17), hair)
    if beard:
        o.box((0, 1.55, 0.1), (0.2, 0.12, 0.05), beard)
        o.box((0, 1.6, 0.11), (0.08, 0.025, 0.02), beard)
    if mustache:
        o.box((0, 1.603, 0.122), (0.1, 0.02, 0.015), mustache)
    return o

# Ilie, hangiul: camasa alba, sort, mustata
inn = person(SHIRT_WHITE, PANTS_BROWN, mustache=HAIR_DARK)
inn.box((0, 0.92, 0.14), (0.38, 0.62, 0.02), APRON)
inn.box((0.27, 0.86, 0.1), (0.06, 0.14, 0.06), WOOD)  # cana
inn.save('hangiu')

# Toma, fierarul: chel, cu barba, sort de piele si ciocan
smith = person(SHIRT_DARK, PANTS_BROWN, hair=HAIR_RED, bald=True, beard=HAIR_RED)
smith.box((0, 0.98, 0.14), (0.4, 0.75, 0.025), LEATHER)
smith.box((0.3, 0.75, 0.05), (0.04, 0.4, 0.04), WOOD)
smith.box((0.3, 0.55, 0.05), (0.08, 0.08, 0.16), METAL)
smith.save('fierar')

# Ana, negustoreasa: rochie verde si basma rosie
seller = person(SCARF_RED, PANTS_BROWN, hair=HAIR_DARK, dress=DRESS_GREEN)
seller.box((0, 1.79, -0.01), (0.26, 0.07, 0.27), SCARF_RED)
seller.box((0, 1.68, -0.12), (0.26, 0.24, 0.05), SCARF_RED)
seller.box((0, 1.18, 0.135), (0.3, 0.4, 0.01), CLOTH_STRIPE)
seller.save('negustoreasa')

# Radu, strajerul: zale, tunica rosie, coif si sulita
guard = person(METAL, PANTS_BROWN, mustache=HAIR_DARK)
guard.box((0, 1.12, 0.0), (0.44, 0.66, 0.28), TABARD)
guard.box((0, 1.81, -0.01), (0.26, 0.1, 0.27), METAL)
guard.box((0, 1.88, -0.01), (0.16, 0.07, 0.18), METAL)
guard.box((0.33, 1.25, 0.15), (0.04, 2.4, 0.04), WOOD_DARK)
guard.box((0.33, 2.47, 0.15), (0.07, 0.2, 0.025), METAL)
guard.save('strajer')

# Mosul Vasile: roba gri, barba si par albe, toiag
elder = person(ROBE_GRAY, ROBE_GRAY, skin=SKIN_OLD, hair=HAIR_WHITE, beard=HAIR_WHITE, dress=ROBE_GRAY)
elder.box((0, 1.5, 0.11), (0.18, 0.22, 0.05), HAIR_WHITE)
elder.box((-0.32, 0.95, 0.12), (0.05, 1.9, 0.05), WOOD_DARK, rz=-4)
elder.save('batran')

# Calatorul (jucatorul): pelerina albastra cu gluga lasata pe spate, desaga
hero = person(CLOAK_BLUE, PANTS_BROWN, hair=HAIR_DARK)
hero.box((0, 1.1, -0.15), (0.48, 0.95, 0.04), CLOAK_BLUE)
hero.box((0, 1.5, -0.17), (0.26, 0.12, 0.1), CLOAK_BLUE)
hero.box((0.15, 1.05, -0.2), (0.2, 0.28, 0.12), LEATHER)
hero.box((0, 0.9, 0.0), (0.45, 0.05, 0.3), LEATHER)
hero.save('calator')

# Obiecte: masa, banca, butoi, taraba (cu painea pe ea)
table = Obj()
table.box((0, 0.76, 0), (1.6, 0.06, 0.8), WOOD)
for x in (-0.7, 0.7):
    for z in (-0.32, 0.32):
        table.box((x, 0.37, z), (0.07, 0.74, 0.07), WOOD_DARK)
table.save('masa')
bench = Obj()
bench.box((0, 0.44, 0), (1.5, 0.05, 0.32), WOOD)
for x in (-0.6, 0.6):
    bench.box((x, 0.21, 0), (0.06, 0.42, 0.28), WOOD_DARK)
bench.save('banca')
barrel = Obj()
for k in range(8):  # doage asezate in cerc
    a = 2 * math.pi * k / 8
    barrel.box((0.3 * math.sin(a), 0.45, 0.3 * math.cos(a)), (0.24, 0.9, 0.05), WOOD, ry=math.degrees(a))
barrel.box((0, 0.88, 0), (0.56, 0.03, 0.56), WOOD_DARK)
for y in (0.15, 0.75):
    for k in range(8):
        a = 2 * math.pi * k / 8
        barrel.box((0.33 * math.sin(a), y, 0.33 * math.cos(a)), (0.27, 0.05, 0.02), METAL, ry=math.degrees(a))
barrel.save('butoi')
stall = Obj()
stall.box((0, 0.85, 0), (2.4, 0.08, 1.0), WOOD)
stall.box((0, 0.45, 0.48), (2.4, 0.8, 0.04), WOOD_DARK)
for x in (-1.15, 1.15):
    for z in (-0.45, 0.45):
        stall.box((x, 1.2, z), (0.08, 2.4, 0.08), WOOD_DARK)
stall.box((0, 2.45, 0.0), (2.6, 0.05, 1.3), CLOTH_STRIPE, rx=8)
for k in range(5):
    stall.box((-0.9 + 0.45 * k, 0.95, 0.1), (0.3, 0.12, 0.2), BREAD)
stall.save('taraba')

# ---------------------------------------------------------------- interfata dialogului

def parchment(w, h):
    im = Image.new('RGBA', (w, h))
    px = im.load()
    for y in range(h):
        for x in range(w):
            n = random.uniform(-7, 7)
            px[x, y] = (int(232 + n), int(214 + n), int(172 + n), 255)
    return im.filter(ImageFilter.SMOOTH_MORE)

# Cutia: 128 x 128, chenar de 24 px (lemn inchis, linie aurie, nituri), interior de pergament.
B = 24
box = parchment(128, 128)
bd = ImageDraw.Draw(box)
for i in range(B):
    shade = int(60 + 40 * (i / B))
    bd.rectangle((i, i, 127 - i, 127 - i), outline=(shade + 30, shade, shade - 25, 255))
bd.rectangle((B - 5, B - 5, 127 - B + 5, 127 - B + 5), outline=(210, 170, 70, 255), width=2)
for cx, cy in ((10, 10), (117, 10), (10, 117), (117, 117)):
    bd.ellipse((cx - 5, cy - 5, cx + 5, cy + 5), fill=(220, 180, 80, 255), outline=(120, 90, 30, 255))
box.save(os.path.join(UI, 'cutie.png'))

def button(path, base, edge):
    im = Image.new('RGBA', (128, 32))
    b = ImageDraw.Draw(im)
    for y in range(32):
        k = 1.15 - 0.3 * y / 31
        b.line((0, y, 127, y), fill=(int(base[0] * k), int(base[1] * k), int(base[2] * k), 255))
    b.rectangle((0, 0, 127, 31), outline=edge + (255,), width=2)
    b.rectangle((3, 3, 124, 28), outline=(edge[0] // 2, edge[1] // 2, edge[2] // 2, 255), width=1)
    im.save(os.path.join(UI, path))

button('buton.png', (96, 64, 38), (210, 170, 70))
button('buton_activ.png', (150, 102, 52), (250, 214, 110))

# Rama portretului: inel auriu, centru transparent.
frame = Image.new('RGBA', (128, 128), (0, 0, 0, 0))
fd = ImageDraw.Draw(frame)
fd.ellipse((2, 2, 125, 125), outline=(120, 86, 30, 255), width=12)
fd.ellipse((6, 6, 121, 121), outline=(222, 182, 82, 255), width=5)
fd.ellipse((14, 14, 113, 113), outline=(150, 110, 40, 255), width=2)
frame.save(os.path.join(UI, 'rama_portret.png'))

# ---------------------------------------------------------------- fontul

src = '/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf'
try:
    from fontTools import subset
    if os.path.exists(src):
        opts = subset.Options()
        opts.layout_features = []
        opts.hinting = False
        f = subset.load_font(src, opts)
        s = subset.Subsetter(opts)
        s.populate(unicodes=list(range(0x20, 0x7F)) + list(range(0xA0, 0x180)) + list(range(0x218, 0x21C)) +
                   [0x2013, 0x2014, 0x2018, 0x2019, 0x201C, 0x201D, 0x201E, 0x2026])
        s.subset(f)
        subset.save_font(f, os.path.join(FONTS, 'DejaVuSerif-ro.ttf'), opts)
except ImportError:
    print('fontTools lipseste: fontul nu a fost regenerat')
print('ok')
