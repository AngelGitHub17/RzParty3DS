#!/bin/bash
# Après « make » : cia/faire_cia.sh base fabrique le .cia (makerom nécessaire).
# cia/faire_cia.sh visuels refait la bannière et l'icône (bannertool nécessaire), seulement si l'image ou le son changent.
set -e; cd "$(dirname "$0")/.."; O=${OUTILS:-/home/claude/outils3ds}
if [ "$1" = visuels ]; then
	BT=$(command -v bannertool || find "$O/bannertool" -type f -name bannertool -perm -u+x | head -1); mkdir -p build; python3 outils/images.py
	python3 - <<'P'
import numpy as np, wave
F=22050; a=np.fromfile('romfs/m_menu.raw','<i2').reshape(-1,2)[:int(F*2.9)].astype(float); n=len(a); a*=np.minimum(1,(n-np.arange(n))/9000)[:,None]
w=wave.open('build/banniere.wav','wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(F); w.writeframes(a.astype('<i2').tobytes())
P
	$BT makebanner -i cia/banniere.png -a build/banniere.wav -o cia/banniere.bnr
	$BT makesmdh -s "RzParty 3DS" -l "RzParty 3DS" -p "DidiKaria - NounoursCorp" -i gfx/icone.png -f visible,allow3d,recordusage -o cia/icone.icn; exit
fi
export MAKEROM=${MAKEROM:-$(command -v makerom || echo $O/Project_CTR/makerom/bin/makerom)}
python3 outils/paquet3ds.py "${1:-base}" "$(cat version.txt)" paquet.json
