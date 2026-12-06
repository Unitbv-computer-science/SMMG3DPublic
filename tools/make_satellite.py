# Genereaza resources/models/satelit (CC0). Rulare: python tools/make_satellite.py [folder]
# Satelit simplu: corp cu folie aurie, doua panouri solare si o antena parabolica. Textura atlas 512x512.
import math, os, random, sys
from PIL import Image, ImageDraw, ImageFilter
random.seed(3)
OUT = sys.argv[1] if len(sys.argv) > 1 else 'resources/models/satelit'
os.makedirs(OUT, exist_ok=True)
W=512; img=Image.new('RGB',(W,W)); d=ImageDraw.Draw(img)
# stanga sus (0..256,0..256): folie aurie sifonata
for y in range(256):
    for x in range(256):
        n=random.random()*40
        img.putpixel((x,y),(int(170+n),int(130+n*0.8),int(40+n*0.3)))
foil=img.crop((0,0,256,256)).filter(ImageFilter.GaussianBlur(1.2)); img.paste(foil,(0,0))
for i in range(14):
    x0,y0=random.randint(0,256),random.randint(0,256); d.line((x0,y0,x0+random.randint(-60,60),y0+random.randint(-60,60)),fill=(230,200,110),width=2)
# dreapta (256..512, 0..512): celule solare
d.rectangle((256,0,511,511),fill=(25,30,60))
for cy in range(8):
    for cx in range(4):
        x=256+cx*64+3; y=cy*64+3
        d.rectangle((x,y,x+57,y+57),fill=(30,50,120))
        for k in range(1,4): d.line((x,y+k*14,x+57,y+k*14),fill=(70,90,160))
        d.line((x+28,y,x+28,y+57),fill=(70,90,160))
# stanga jos (0..256, 256..512): alb mat pentru antena si suporti
d.rectangle((0,256,255,511),fill=(225,225,220))
for i in range(0,256,32): d.line((0,256+i,255,256+i),fill=(200,200,196))
img.save(os.path.join(OUT, 'satelit.png'))
V=[];T=[];N=[];F=[]
def box(c,s,uv):
    (u0,v0,u1,v1)=uv
    cx,cy,cz=c; sx,sy,sz=[k/2 for k in s]
    faces=[((1,0,0),[(1,-1,-1),(1,1,-1),(1,1,1),(1,-1,1)]),((-1,0,0),[(-1,-1,1),(-1,1,1),(-1,1,-1),(-1,-1,-1)]),
           ((0,1,0),[(-1,1,-1),(-1,1,1),(1,1,1),(1,1,-1)]),((0,-1,0),[(-1,-1,1),(-1,-1,-1),(1,-1,-1),(1,-1,1)]),
           ((0,0,1),[(-1,-1,1),(1,-1,1),(1,1,1),(-1,1,1)]),((0,0,-1),[(1,-1,-1),(-1,-1,-1),(-1,1,-1),(1,1,-1)])]
    for n,q in faces:
        N.append(n); ni=len(N); idx=[]
        for k,(a,b,e) in enumerate(q):
            V.append((cx+a*sx,cy+b*sy,cz+e*sz)); T.append([(u0,v0),(u1,v0),(u1,v1),(u0,v1)][k]); idx.append(len(V))
        F.append([(i,i,ni) for i in idx])
FOIL=(0.01,0.51,0.49,0.99); PANEL=(0.51,0.01,0.99,0.99); WHITE=(0.01,0.01,0.49,0.49)
box((0,0,0),(1.2,1.6,1.2),FOIL)
for s in (-1,1):
    box((s*0.85,0,0),(0.5,0.08,0.08),WHITE)
    box((s*2.6,0,0),(3.0,0.04,1.1),PANEL)
# antena parabolica pe +Y
seg=24; rings=6; R=0.9; base=len(V)
for r in range(rings+1):
    t=r/rings; rad=R*t; y=0.8+0.15+0.35*t*t
    for k in range(seg+1):
        a=2*math.pi*k/seg; V.append((rad*math.cos(a),y,rad*math.sin(a))); T.append((0.02+0.45*k/seg,0.02+0.45*t))
        nx,ny,nz=-2*0.35/R/R*rad*math.cos(a)*t, 1, -2*0.35/R/R*rad*math.sin(a)*t
        l=math.sqrt(nx*nx+ny*ny+nz*nz); N.append((nx/l,ny/l,nz/l))
for r in range(rings):
    for k in range(seg):
        a=base+r*(seg+1)+k+1; b=a+1; c=a+seg+1; e=c+1
        F.append([(a,a,a),(c,c,c),(b,b,b)]); F.append([(b,b,b),(c,c,c),(e,e,e)])
        F.append([(a,a,a),(b,b,b),(c,c,c)]); F.append([(b,b,b),(e,e,e),(c,c,c)])
box((0,0.88,0),(0.12,0.2,0.12),WHITE)
with open(os.path.join(OUT, 'satelit.mtl'),'w') as f: f.write("newmtl satelit\nKd 1 1 1\nKs 0.4 0.4 0.4\nNs 48\nmap_Kd satelit.png\n")
with open(os.path.join(OUT, 'satelit.obj'),'w') as f:
    f.write("# Satelit generat de tools/make_satellite.py (SMMG3D), CC0\nmtllib satelit.mtl\nusemtl satelit\n")
    for v in V: f.write("v %.4f %.4f %.4f\n"%v)
    for t in T: f.write("vt %.4f %.4f\n"%(t[0],1-t[1]))
    for n in N: f.write("vn %.4f %.4f %.4f\n"%n)
    for fc in F: f.write("f "+" ".join("%d/%d/%d"%x for x in fc)+"\n")
print(len(V),'verts',len(F),'faces')
