#!/bin/bash
# voir.sh sortie.png mini[:accel] … : filme chaque mini-jeu (joueur automatique), 7 images les plus différentes par jeu, une ligne par jeu
S=$1; shift; rm -f /tmp/ligne_*.png; k=0
for a in "$@"; do m=${a%%:*}; x=1; [[ $a == *:* ]] && x=${a##*:}; X="$XX"; [[ $m == M* ]] && { X="-DMODE=${m#M} $XX"; m=${R:-0}; [[ $m == t ]] && m=-1; }; cd ${JEU:-/home/claude/RzParty3DS}; rm -f build_v/main.o build_v/jeu.*
docker exec dk make -s SUF=_v DEF="-DROBOT=$m -DJOUEURS=${J:-5} -DACCEL=$x -DHUMAINS=${H:-1} ${X}" 2>&1 | grep -i " error"; cd ${ESSAIS:-/home/claude/outils3ds}; ./emu.sh ${JEU:-/home/claude/RzParty3DS}/build_v/jeu.3dsx ${D:-48} 0.5 /tmp/vv >/dev/null
python3 - $k <<'P'
import glob,sys
from PIL import Image,ImageChops,ImageStat
ims=[Image.open(p).crop((210,247,610,727)) for p in sorted(glob.glob('/tmp/vv/*.jpg'))]
def bon(i):
    return ImageStat.Stat(i.crop((45,280,355,470)).convert('RGB')).mean[2]>90 and ImageStat.Stat(i.crop((42,242,52,470)).convert('RGB')).mean[2]>90
ims=[i for i in ims if bon(i)][2:]; L=[i.convert('L').resize((80,96)) for i in ims]
pris=[len(ims)-1] if ims else []
while ims and len(pris)<min(7,len(ims)):
    d=[min(ImageStat.Stat(ImageChops.difference(L[i],L[j])).mean[0] for j in pris) for i in range(len(ims))]; pris.append(max(range(len(ims)),key=lambda i:d[i]))
o=Image.new('RGB',(7*284,336))
for n,i in enumerate(sorted(pris)): o.paste(ims[i].resize((280,336)),(n*284,0))
o.save(f'/tmp/ligne_{sys.argv[1]}.png')
P
k=$((k+1)); done
python3 - $S <<'P'
import glob,sys
from PIL import Image
f=[Image.open(p) for p in sorted(glob.glob('/tmp/ligne_*.png'))]; o=Image.new('RGB',(f[0].width,340*len(f)))
for n,i in enumerate(f): o.paste(i,(0,340*n))
o.save(sys.argv[1])
P
