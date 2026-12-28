#!/usr/bin/env python3
"""Musiques et bruitages originaux de RzParty 3DS, synthétisés de zéro (marimba, ukulélé, basse, sifflet). PCM16, 22050 Hz."""
import numpy as np, os
R=os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),'romfs'); F=22050; rng=np.random.RandomState(7)
hz=lambda n:440*2**((n-69)/12)
def marimba(n,d=.9,v=1):
    t=np.arange(int(d*F))/F; f=hz(n); s=np.sin(2*np.pi*f*t)*np.exp(-t*5.5)+.32*np.sin(2*np.pi*f*3.93*t)*np.exp(-t*17)+.10*np.sin(2*np.pi*f*9.2*t)*np.exp(-t*45); m=int(.006*F); s[:m]+=rng.randn(m)*.12*np.linspace(1,0,m); return s*v*np.minimum(1,t/.002)
def corde(n,d=.7,v=1,am=.994,sombre=.5):                       # corde pincée (Karplus-Strong)
    f=hz(n); p=int(round(F/f-.5)); b=rng.uniform(-1,1,p); b=np.convolve(np.r_[b,b],[sombre,1-sombre],'same')[:p]; N=int(d*F); o=np.empty(N+p); o[:p]=b
    for i in range(p,N+p,p):
        q=o[i-p:i]; r=am*.5*(q+np.r_[o[i-p-1] if i>p else q[-1],q[:-1]]); k=min(p,N+p-i); o[i:i+k]=r[:k]
    s=o[:N]; return s*v*np.minimum(1,np.arange(N)[::-1]/400)
def basse(n,d=.45,v=1): t=np.arange(int(d*F))/F; f=hz(n); return (np.sin(2*np.pi*f*t)+.35*np.sin(4*np.pi*f*t)*np.exp(-t*6)+.12*np.sin(6*np.pi*f*t)*np.exp(-t*10))*np.exp(-t*3.2)*np.minimum(1,t/.006)*np.minimum(1,(d-t)/.03)*v
def sifflet(n,d=.4,v=1):
    t=np.arange(int(d*F))/F; f=hz(n)*(1+.006*np.sin(2*np.pi*5.5*t)*np.minimum(1,t/.15)); ph=2*np.pi*np.cumsum(f)/F; return (np.sin(ph)+.13*np.sin(2*ph)+rng.randn(len(t))*.02)*np.minimum(1,t/.03)*np.minimum(1,(d-t)/.05)*v
def claque(v=1): t=np.arange(int(.12*F))/F; b=rng.randn(len(t)); b=b-np.convolve(b,np.ones(5)/5,'same'); return b*(np.exp(-t*60)+.6*np.exp(-np.abs(t-.012)*220))*v
def shaker(v=1): t=np.arange(int(.07*F))/F; b=np.diff(np.diff(rng.randn(len(t)+2))); return b*np.sin(np.pi*np.minimum(1,t/.07))**2*.35*v
def caisse(v=1): t=np.arange(int(.22*F))/F; return np.sin(2*np.pi*(52*t+38/18*(1-np.exp(-t*18))))*np.exp(-t*15)*v
def boucle(L,ev,rev=.18):
    N=int(L*F); b=np.zeros((2,N))
    for t,s,pan in ev: i=(int(t*F)+np.arange(len(s)))%N; np.add.at(b[0],i,s*np.sqrt(1-pan)); np.add.at(b[1],i,s*np.sqrt(pan))
    n=int(.9*F); o=[]
    for c in b: ir=rng.randn(n)*np.exp(-np.arange(n)/F*7); ir=np.convolve(ir,np.ones(4)/4,'same'); ir/=np.sqrt((ir**2).sum()); o.append(c+rev*np.fft.irfft(np.fft.rfft(c)*np.fft.rfft(ir,N),N))
    return np.array(o)
def ecrit(nom,b,v=.8): b=np.tanh(b/np.abs(b).max()*1.5); b=b/np.abs(b).max()*v; (b.T*32767).astype('<i2').tofile(f'{R}/{nom}.raw')
AC={'C':(60,64,67,72),'F':(60,65,69,72),'G':(59,62,67,71),'Am':(60,64,69,72),'Dm':(62,65,69,74),'Em':(59,64,67,71),'E7':(59,62,64,68),'D7':(60,62,66,69)}; BA={'C':36,'F':41,'G':43,'Am':45,'Dm':38,'Em':40,'E7':40,'D7':38}
def morceau(nom,bpm,suite,chant,inst,uk=.30,swing=.0,perc=1,v=.8):
    n=60/bpm; ev=[]; L=len(suite)*4*n
    for m,a in enumerate(suite):
        T=m*4*n
        for k,(x,bas) in enumerate(((0,0),(1,.0),(1.5,1),(2.5,1),(3,0),(3.5,1))):
            notes=AC[a] if not bas else AC[a][::-1]
            for q,no in enumerate(notes): ev.append((T+(x+(swing if x%1 else 0))*n+q*.011,corde(no,.5,uk*(.8 if bas else 1)),.33))
        for x,no in((0,BA[a]),(1.5,BA[a]+7),(2,BA[a]+(12 if m%2 else 0)),(3,BA[a]+7)): ev.append((T+(x+(swing if x%1 else 0))*n,basse(no,.42,.85),.5))
        for x in(0,2): ev.append((T+x*n,caisse(.75*perc),.5))
        for x in(1,3): ev.append((T+x*n,claque(.30*perc),.58))
        for x in range(8): ev.append((T+(x/2+(swing if x%2 else 0))*n,shaker(.5 if x%2 else .28),.72))
    t=0
    for no,d in chant:
        if no:
            x=t+(swing if t%1 else 0)
            if inst=='marimba': ev.append((x*n,marimba(no,1,.62),.45)); ev.append((x*n,marimba(no-12,.8,.22),.6))
            else: ev.append((x*n,sifflet(no,max(.12,d*n*.92),.27),.45)); ev.append((x*n,marimba(no-12,.8,.30),.62))
        t+=d
    assert abs(t-len(suite)*4)<1e-6,(nom,t); ecrit(nom,boucle(L,ev),v)
c,d,e,f,g,a,b,C,D,E,Fh,G,A=72,74,76,77,79,81,83,84,86,88,89,91,93
A1=[(g,1),(e,.5),(g,.5),(C,1),(g,1),(a,.5),(a,.5),(f,.5),(a,.5),(g,2),(e,1),(d,.5),(e,.5),(g,1),(e,1),(d,.5),(e,.5),(f,.5),(d,.5),(g,2)]
A2=[(g,1),(e,.5),(g,.5),(C,1),(D,1),(E,.5),(D,.5),(C,.5),(a,.5),(C,2),(a,.5),(b,.5),(C,.5),(a,.5),(g,1),(e,1),(f,.5),(e,.5),(d,.5),(b-12,.5),(c,2)]
B1=[(a,1.5),(C,.5),(a,1),(f,1),(g,1.5),(C,.5),(g,2),(a,.5),(a,.5),(b,.5),(C,.5),(D,1),(b,1),(C,3),(0,1)]
morceau('m_menu',112,['C','F','C','G','C','F','Dm','C','F','C','D7','G','C','F','G','C'][:8]+['F','C','G','C'],A1[:]+A2+B1,'sifflet',v=.72)
r=np.random.RandomState(3)
J=[(e,.5),(g,.5),(a,.5),(g,.5),(C,.5),(a,.5),(g,1),(f,.5),(a,.5),(C,.5),(a,.5),(D,.5),(C,.5),(a,1),(g,.5),(b,.5),(D,.5),(b,.5),(G,1),(D,1),(E,.5),(D,.5),(C,.5),(g,.5),(e,1),(0,1),
   (a,.5),(C,.5),(E,.5),(C,.5),(A,1),(E,1),(f,.5),(a,.5),(C,.5),(a,.5),(Fh,1),(C,1),(d,.5),(f,.5),(a,.5),(C,.5),(D,1),(a,1),(b,.5),(a,.5),(g,.5),(f,.5),(d,1),(g,1)]
morceau('m_jeu',138,['C','F','G','C','Am','F','Dm','G'],J,'marimba',uk=.24,v=.66)
morceau('m_podium',124,['F','G','Em','Am','Dm','G','C','C'],[(A,1),(G,.5),(Fh,.5),(C,2),(b,.5),(D,.5),(G,1),(D,2),(G,1),(E,.5),(D,.5),(b,2),(C,.5),(E,.5),(A,1),(E,2),(Fh,1),(E,.5),(D,.5),(a,2),(b,.5),(C,.5),(D,1),(G,2),(E,1),(C,.5),(D,.5),(E,1),(G,1),(C,3),(0,1)],'sifflet',v=.74)
def T(d): return np.arange(int(d*F))/F
def sfx(nom,s,v=.85): s=s/np.abs(s).max()*v; s=s*np.minimum(1,np.arange(len(s))[::-1]/80); (s*32767).astype('<i2').tofile(f'{R}/s_{nom}.raw')
def suite(l,d,ins=marimba):
    L=max(x for x,_ in l)+d; o=np.zeros(int(L*F)+9)
    for x,no in l: s=ins(no,d); i=int(x*F); o[i:i+len(s)]+=s
    return o
def balaye(f0,f1,d,k=1): t=T(d); fr=f0*(f1/f0)**(t/d); return np.sin(2*np.pi*np.cumsum(fr)/F)*np.exp(-t*k/d)
sfx('clic',marimba(84,.16),.5); sfx('valide',suite([(0,79),(.07,84)],.4),.7); sfx('retour',suite([(0,79),(.07,74)],.3),.6)
sfx('juste',suite([(0,83),(.06,88)],.35),.75)
t=T(.32); sfx('faux',np.tanh(3*(np.sin(2*np.pi*156*t)+np.sin(2*np.pi*147*t)))*np.exp(-t*7),.5)
sfx('bip',marimba(76,.4),.8); sfx('go',suite([(0,88),(0,83),(0,76),(.02,95)],.9),.95)
t=T(.25); sfx('tape',np.sin(2*np.pi*(150*t+40/30*(1-np.exp(-t*30))))*np.exp(-t*22)+.5*rng.randn(len(t))*np.exp(-t*70),.9); sfx('vide',np.convolve(rng.randn(len(t)),np.ones(14)/14,'same')*np.exp(-t*26),.6)
sfx('dore',suite([(0,88),(.05,91),(.10,96),(.15,100)],.5),.8); sfx('taupe',balaye(300,620,.10,1),.35)
t=T(.7); sfx('saut',balaye(260,980,.35,1.2),.6); sfx('chute',np.r_[balaye(900,140,.55,.6),caisse(1.2)],.7)
t=T(.13); b_=rng.randn(len(t)); sfx('glisse',np.convolve(b_,np.ones(9)/9,'same')*np.sin(np.pi*t/.13)**2,.40)
sfx('marche',suite([(0,67),(.09,71),(.18,74)],.35),.7); sfx('bloque',suite([(0,60),(.10,59)],.35),.8); sfx('tic',marimba(96,.06),.35)
sfx('manche',suite([(0,72),(.12,76),(.24,79),(.36,84),(.36,76)],.9),.85); sfx('coeur',suite([(0,72),(.15,67),(.3,63)],.6),.75)
v=np.zeros(int(2.6*F)); 
for _ in range(420): i=int(rng.beta(1.4,2.2)*2.3*F); s=claque(rng.uniform(.3,1)); v[i:i+len(s)]+=s
sfx('bravo',v+np.r_[suite([(0,72),(.13,76),(.26,79),(.42,84),(.42,79),(.42,76)],1.3)*3,np.zeros(len(v))][:len(v)],.9)
t=T(.16); sfx('declic',np.r_[rng.randn(int(.012*F))*np.linspace(1,.2,int(.012*F)),np.zeros(int(.045*F)),rng.randn(int(.02*F))*np.linspace(.8,0,int(.02*F)),np.zeros(400)],.7)
t=T(.7); b=np.convolve(rng.randn(len(t)),np.ones(9)/9,'same'); sfx('plouf',b*np.exp(-t*7)*np.minimum(1,t/.01)*1.6+np.sin(2*np.pi*(150*t+90*t*t))*np.exp(-t*16)*.8+np.sin(2*np.pi*np.cumsum(500+900*((t*9)%1))/F)*np.exp(-t*6)*.12,.8)
t=T(.09); sfx('pas',np.sin(2*np.pi*(190*t-500*t*t))*np.exp(-t*50)+np.convolve(rng.randn(len(t)),np.ones(4)/4,'same')*np.exp(-t*90)*.4,.6)
# ── Cris en folie et Cache-cache : huit bêtes et une cloche, sur les mêmes contours que la version web, avec un timbre de voix (formants) au lieu d'un son brut
def interp(pts,t): return np.interp(t,[p[0] for p in pts],[p[1] for p in pts])
def voix(f,g,formes,d,vib=(0,0),souffle=.04,rug=0):
    t=T(d); fr=interp(f,t)+vib[1]*np.sin(2*np.pi*vib[0]*t); ph=2*np.pi*np.cumsum(fr)/F; o=np.zeros(len(t))
    for h in range(1,40):
        fh=fr*h; a=sum(p*np.exp(-((fh-c)/l)**2) for c,l,p in formes)+.03/h; a=np.where(fh<9500,a,0); o+=a*np.sin(ph*h+h*.7)
    o+=souffle*np.convolve(rng.randn(len(t)),np.ones(3)/3,'same'); e=interp([(0,0)]+g,t)
    if rug: e=e*(1-rug*.5+rug*.5*np.sign(np.sin(2*np.pi*38*t))*np.minimum(1,np.abs(np.sin(2*np.pi*38*t))*3))
    return o*e
def repete(s,quand): n=int((max(quand)+.02)*F)+len(s); o=np.zeros(n); [np.add.at(o,int(q*F)+np.arange(len(s)),s) for q in quand]; return o
sfx('bete0',repete(voix([(0,170),(.08,140),(.2,108)],[(.02,1),(.16,.8),(.24,0)],[(620,240,1),(1250,320,.7)],.24,rug=1),[0,.34]))
sfx('bete1',voix([(0,480),(.22,820),(.45,760),(.85,470)],[(.06,1),(.6,.8),(.9,0)],[(1000,420,1),(2600,700,.45)],.9,(6,10)))
sfx('bete2',repete(voix([(0,430),(.05,330),(.15,200)],[(.012,1),(.1,.6),(.17,0)],[(650,260,1),(1500,500,.6)],.17,souffle=.35),[0,.32]))
sfx('bete3',voix([(0,112),(.35,150),(.9,138),(1.35,100)],[(.18,.8),(.5,1),(1.05,.8),(1.4,0)],[(420,170,1),(820,240,.45),(2300,500,.08)],1.4,(5,3)))
sfx('bete4',repete(voix([(0,340),(.1,300),(.15,260)],[(.012,1),(.11,.7),(.16,0)],[(1150,260,1),(2350,420,.9)],.16,(58,26)),[0,.24,.48]))
sfx('bete5',np.r_[voix([(0,380),(.12,410),(.34,360)],[(.06,1),(.28,.8),(.4,0)],[(400,200,1)],.42,(5,4),.02),np.zeros(int(.12*F)),voix([(0,370),(.2,400),(.7,345)],[(.08,1),(.5,.8),(.8,0)],[(390,200,1)],.8,(7,9),.02)])
sfx('bete6',repete(voix([(0,2300),(.05,3100),(.09,2700)],[(.01,1),(.06,.8),(.1,0)],[(2700,900,1)],.1,souffle=.02),[0,.13,.26,.5]))
sfx('bete7',np.r_[voix([(0,480),(.12,560)],[(.02,.9),(.1,.8),(.13,0)],[(1100,380,1),(2700,600,.6)],.14),voix([(0,620),(.12,700)],[(.02,.9),(.1,.8),(.13,0)],[(1200,380,1),(2800,600,.6)],.14),voix([(0,720),(.12,800)],[(.02,1),(.1,.8),(.13,0)],[(1300,380,1),(2900,600,.6)],.14),voix([(0,860),(.25,900),(.75,640)],[(.03,1),(.55,.9),(.8,0)],[(1350,420,1),(3000,700,.6)],.8,(7,14))])
t=T(1.6); cl=sum(a*np.sin(2*np.pi*f*t)*np.exp(-t*k) for f,a,k in((880,1,2.4),(1108,.5,3),(1760,.55,3.6),(2637,.3,5),(3520,.18,8))); sfx('cloche',cl+np.r_[np.zeros(int(.28*F)),cl[:-int(.28*F)]]*.9,.95)
