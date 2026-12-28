"""python3 outils/carte.py <dossier du dépôt rzparty> : la carte du Tour du monde (gfx/carte.png), à partir des continents de GlobeView.ts et des chemins de source/donnees.c.
Ensuite : tex3ds -f rgb565 -z auto gfx/carte.png -o romfs/carte.t3x"""
import re, sys
from PIL import Image, ImageDraw
K=4; W,H=400,224; im=Image.new('RGB',(W*K,H*K)); d=ImageDraw.Draw(im); e=.4*K
for y in range(H*K): t=abs(y/(H*K)-.5)*2; d.line([(0,y),(W*K,y)],fill=tuple(int(a+(b-a)*t) for a,b in zip((94,184,242),(150,214,250))))
t=open(sys.argv[1]+'/packages/client/src/game/GlobeView.ts').read(); l=re.findall(r'"([^"]+)"',t[t.index('CONTINENTS: string[] = ['):].split('];')[0])
for c in l:
    p=[tuple(float(v)*e for v in q.split(',')) for q in c.split()]
    d.polygon([(x,y+1.6*K) for x,y in p],fill=(74,150,190)); d.polygon(p,fill=(155,224,122)); d.line(p+[p[0]],fill=(108,191,85),width=int(1.4*K),joint='curve')
g=re.search(r'GLOBE\[NB_GLOBE\] = \{(.*)\};',open('source/donnees.c').read()).group(1); c=[(int(x),int(y),[int(v) for v in vs.split(',')]) for vs,x,y in re.findall(r'\{-?\d+, -?\d+, \d+, \{([^}]*)\}, (\d+), (\d+)\}',g)]
def trait(a,b):
    for w,f in((3.4,(30,42,74)),(2.2,(255,255,255))): d.line([a,b],fill=f,width=int(w*K))
for fois in (0,1):
    for i,(x,y,vs) in enumerate(c):
        for v in vs:
            if v<i: continue
            X,Y=c[v][:2]; w,f=((3.4,(30,42,74)),(2.0,(255,255,255)))[fois]
            for dx in ((0,) if abs(X-x)<500 else (1000,-1000)):
                a=(x,y); b=(X+dx if (X<x)==(dx>0) or not dx else X,Y)
                if dx and (b[0]-x)*(1 if dx>0 else -1)<0: a,b=(x+dx,y),(X,Y)
                d.line([(a[0]*e,a[1]*e),(b[0]*e,b[1]*e)],fill=f,width=int(w*K))
im.resize((W,H),Image.LANCZOS).save('gfx/carte.png'); print(len(l),'continents',len(c),'cases')
