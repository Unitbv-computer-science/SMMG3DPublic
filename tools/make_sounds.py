# Sunete generate procedural pentru resources/sounds (CC0).
# Rulare: python tools/make_sounds.py <folder>, apoi conversie in OGG, de exemplu:
#   for f in <folder>/*.wav; do ffmpeg -i $f -c:a libvorbis -q:a 3 resources/sounds/$(basename ${f%.wav}).ogg; done
import numpy as np, wave, sys, os
SR=44100; out=sys.argv[1]; rng=np.random.default_rng(7)
def save(name,x):
    x=np.asarray(x,dtype=np.float64); x=x/ (np.max(np.abs(x))+1e-9)*0.85
    with wave.open(os.path.join(out,name+'.wav'),'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes((x*32767).astype('<i2').tobytes())
def t(sec): return np.arange(int(SR*sec))/SR
def lp(x,a):  # filtru trece-jos de ordinul 1
    y=np.empty_like(x); s=0.0
    for i,v in enumerate(x): s+=a*(v-s); y[i]=s
    return y
def lpf(x,cut):  # trece-jos rapid cu FFT
    X=np.fft.rfft(x); f=np.fft.rfftfreq(len(x),1/SR); X[f>cut]*=np.exp(-((f[f>cut]-cut)/(cut*0.3))**2); return np.fft.irfft(X,len(x))
def bpf(x,lo,hi):
    X=np.fft.rfft(x); f=np.fft.rfftfreq(len(x),1/SR); X[(f<lo)|(f>hi)]=0; return np.fft.irfft(X,len(x))
def loopfade(x,sec=0.5):  # bucla fara clic: amesteca sfarsitul in inceput
    n=int(SR*sec); a=np.linspace(0,1,n); y=x[:-n].copy(); y[:n]=y[:n]*a+x[-n:]*(1-a); return y
def env(n,att,dec):
    e=np.ones(n); a=int(att*SR); e[:a]=np.linspace(0,1,a); e*=np.exp(-np.arange(n)/(dec*SR)); return e
# vant: zgomot filtrat cu rafale lente
T=t(12.5); n=rng.standard_normal(len(T)); g=lpf(rng.standard_normal(len(T)),0.4); g=(g-g.min())/(g.max()-g.min())
save('vant',loopfade(bpf(n,150,900)*(0.3+0.7*g)+0.3*bpf(n,900,2500)*g))
# ploaie: zgomot alb filtrat + picaturi
T=t(10.5); x=bpf(rng.standard_normal(len(T)),800,9000)*0.5
for i in rng.integers(0,len(T)-2000,1500):
    f=rng.uniform(1500,5000); k=np.arange(1500); x[i:i+1500]+=0.6*np.sin(2*np.pi*f*k/SR)*np.exp(-k/120)*rng.uniform(.2,1)
save('ploaie',loopfade(x))
# tunet: bubuitura joasa cu mai multe impulsuri
T=t(5.0); x=np.zeros(len(T))
for s in [0,0.15,0.4,0.9,1.5]:
    i=int(s*SR); m=len(T)-i; x[i:]+=lpf(rng.standard_normal(m),180)*env(m,0.02,0.9+s)*rng.uniform(.5,1)
x+=bpf(rng.standard_normal(len(T)),40,3000)*env(len(T),0.001,0.08)*0.8
save('tunet',x)
# valuri: zgomot modulat lent
T=t(16.5); n=lpf(rng.standard_normal(len(T)),1200); w=0.5+0.5*np.sin(2*np.pi*T/5.5)**3; w=np.clip(w,0,1)**1.5
save('valuri',loopfade(n*(0.15+w)))
# bule sub apa
T=t(8.5); x=lpf(rng.standard_normal(len(T)),300)*0.3
for i in rng.integers(0,len(T)-8000,90):
    f0=rng.uniform(300,900); k=np.arange(6000); ph=np.cumsum(2*np.pi*(f0*(1+k/6000))/SR); x[i:i+6000]+=np.sin(ph)*np.exp(-k/900)
save('bule',loopfade(x))
# foc: trosnituri peste zgomot
T=t(8.5); x=lpf(rng.standard_normal(len(T)),500)*0.6
for i in rng.integers(0,len(T)-400,600): x[i:i+400]+=rng.standard_normal(400)*np.exp(-np.arange(400)/40)*rng.uniform(.3,1.5)
save('foc',loopfade(x))
# elice / drona: ton cu armonice si batai
T=t(4.5); f=180; x=sum(np.sin(2*np.pi*f*h*T)/h for h in range(1,8))*(0.7+0.3*np.sin(2*np.pi*23*T))+0.2*bpf(rng.standard_normal(len(T)),1000,4000)
save('elice',loopfade(x))
# sonar: ping cu ecou
T=t(3.0); x=np.zeros(len(T))
for d,a in [(0,1),(0.6,.35),(1.2,.12)]:
    i=int(d*SR); m=len(T)-i; x[i:]+=a*np.sin(2*np.pi*1250*t(m/SR))*env(m,0.005,0.35)
save('sonar',x)
# pasari: ciripit
T=t(9.0); x=np.zeros(len(T))
for i in rng.integers(0,len(T)-9000,40):
    k=np.arange(int(SR*rng.uniform(.06,.15))); f=rng.uniform(2500,4500)+1200*np.sin(2*np.pi*rng.uniform(15,30)*k/SR)
    x[i:i+len(k)]+=np.sin(np.cumsum(2*np.pi*f/SR))*np.sin(np.pi*k/len(k))
save('pasari',loopfade(x+0.05*bpf(rng.standard_normal(len(T)),200,800)))
# clopot (atentionare, semafor, vapor)
T=t(3.0); x=sum(a*np.sin(2*np.pi*660*r*T)*np.exp(-T/(1.2/r)) for r,a in [(1,1),(2.0,.5),(2.76,.4),(5.4,.2)])
save('clopot',x)
# muzica de fundal: acorduri lente (La minor, Fa, Do, Sol)
T=t(16.0); x=np.zeros(len(T)); chords=[[220,261.6,329.6],[174.6,220,261.6],[130.8,196,261.6],[196,246.9,293.7]]
for c,ch in enumerate(chords):
    i=int(c*4*SR); seg=t(4.6); e=np.minimum(1,seg/1.0)*np.exp(-np.maximum(0,seg-3.4)/0.4)
    s=sum(np.sin(2*np.pi*f*seg)+0.3*np.sin(2*np.pi*2*f*seg+0.5) for f in ch)*e
    m=min(len(s),len(T)-i); x[i:i+m]+=s[:m]
save('muzica_ambient',loopfade(lpf(x,2000),0.6))
# zumzet electric (depozit, robot)
T=t(4.0); x=np.sin(2*np.pi*120*T)+0.5*np.sin(2*np.pi*240*T)+0.3*np.sin(2*np.pi*360*T)+0.1*bpf(rng.standard_normal(len(T)),2000,6000)
save('zumzet',loopfade(x))
# claxon: doua tonuri (terta mare) cu armonice, ca la masini
T=t(0.7); x=sum(np.sign(np.sin(2*np.pi*f*T))*0.5+np.sin(2*np.pi*2*f*T)*0.3 for f in (415,523))
x=lpf(x,3500)*env(len(T),0.01,5.0); x[-int(0.05*SR):]*=np.linspace(1,0,int(0.05*SR))
save('claxon',x)
print('ok')
