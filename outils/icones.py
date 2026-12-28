#!/usr/bin/env python3
"""Planches d'icônes de l'écran : Twemoji (npm pack @twemoji/svg, CC-BY 4.0) et les moutons de RzParty.
Usage : icones.py <dossier des svg Twemoji> <dossier rzparty> ; écrit gfx/icones/*.png, gfx/*.t3s et source/icones.h. Puis tex3ds (voir la fin)."""
import cairosvg, os, re, subprocess, sys
TW, RZ = sys.argv[1:3]; R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); D = R + '/gfx/icones'
L = {'OMBRE': '🐘 🦒 🐇 🐌 🦀 🐙 🚲 ✈️ 🎸 ☂️ 🔑 🍐 ⚓ 🦋 🐢 🐓 🌵 🦕 🐈 🍄 🏰 ⛵ 🐿️ 🦢', 'FRUIT': '🍎 🍌 🍇 🍓 🍒 🍍 🥝 🍑 🍋 🥥', 'GARE': '🏠 🏰 🌲 🏖️ ⛰️ 🏭 🎡 🐄',
     'CHAINE': '🐟 🍳 ⚽ 🌦️ 🎤 🦁 🚀 🎬', 'DIVERS': '💣 💥 🥬 🪙 🎁 🎲 🏆 ⭐ ❤️ 👑 🔥 🌋 🎪 🎟️ 📷 🚆 🚕 🚁 🛩️ 🎈 🗺️ 🗿 🦖 🛸 🌪️ 🌴 🧨 ☀️ 🌙 🎯 🛒 🎭 ✏️ 🃏 🧩 ⛵ 🤝 💬 ⏱️ 🕵️ 🎡 🏁 🍀 🪢 🔒 🏝️ 🌍 ⚡',
     'BETE': '🐸 🐱 🐶 🐮 🦆 🦉 🐭 🐓', 'STAND': '🎪 🍭 🧇 🍎 🎁 🚂 🦆 🪞 🚤 🌊 🥊 🥫 🎯 🔨 ⛲ 👻 🏚️ 🎁 🗼 🚂 🎠 🤡 🚗 🪂 🧹 🎢 🎡 🎆', 'CARTEK': '🧸 🎟️ 📸 🎂 🍦 🍿 🔌 🧽 🎪 🎡 🌬️ 🪞 🗺️ 🎀', 'PHOTO_': '🍕 🏛️ 🛍️', 'DRAPEAU': '🇮🇹 🇲🇦 🇪🇬 🇲🇬 🇮🇳 🇸🇬 🇯🇵 🇦🇺 🇧🇷 🇲🇽 🇺🇸 🇨🇦', 'PLUS': '💀 🐉 🔔 🔊 🙈 👀 ✋'}
N = 'BOMBE BOUM SALADE PIECE CADEAU DE COUPE ETOILE COEUR COURONNE FEU VOLCAN KERMESSE TICKET PHOTO TRAIN TAXI HELICO AVION BALLON CARTE STATUE DINO OVNI TORNADE PALMIER PETARD SOLEIL LUNE CIBLE BOUTIQUE MASQUES CRAYON JOKER PUZZLE BATEAU AMIS BULLE CHRONO DETECTIVE ROUE ARRIVEE TREFLE CORDE CADENAS ILE GLOBE ECLAIR'.split()
def fic(e):
    c = [f'{ord(x):x}' for x in e]; 
    for v in ('-'.join(c), '-'.join(x for x in c if x != 'fe0f')):
        if os.path.exists(f'{TW}/{v}.svg'): return f'{TW}/{v}.svg'
    sys.exit('absent : ' + e)
os.makedirs(D, exist_ok=True); noms = []; h = ['// Écrit par outils/icones.py', '#pragma once', 'enum {']
for g, l in L.items():
    for i, e in enumerate(l.split()):
        n = f'{g.lower()}{i:02d}'; cairosvg.svg2png(url=fic(e), write_to=f'{D}/{n}.png', output_width=46, output_height=46); noms.append(n)
    h.append(f'\tI_{g} = {len(noms) - len(l.split())},')
    if g == 'DIVERS': h_div = len(noms) - len(N)
h.append(f'\tI_CRANE = {len(noms) - 7}, I_DRAGON, I_CLOCHE, I_SON, I_CACHE, I_YEUX, I_MAIN,'); base = h_div; h += [f'\tI_{x} = {base + i},' for i, x in enumerate(N)]; assert len(N) == len(L['DIVERS'].split())
# moutons : on exécute la fonction sheep() de RzParty telle quelle
t = open(RZ + '/packages/minigames/src/mouton/view.ts').read(); a = t.index('const WOOL'); b = t.index('/** « Drôle de mouton »'); js = t[a:b].replace('(odd: Oddity | null): string', '(odd)').replace('(x: number)', '(x)')
js += "\nconsole.log(JSON.stringify([null,'chapeau','dodo','cornes','retourne','fleur','surpris','moustache','clin'].map(sheep)))"
import json; S = json.loads(subprocess.run(['node', '-e', js], capture_output=True, text=True, check=True).stdout)
h.append(f'\tI_MOUTON = {len(noms)},      // le mouton normal, puis les huit drôles')
for i, s in enumerate(S): cairosvg.svg2png(bytestring=s.replace('<svg ', '<svg xmlns="http://www.w3.org/2000/svg" ').encode(), write_to=f'{D}/mouton{i}.png', output_width=62, output_height=50); noms.append(f'mouton{i}')
h += [f'\tNB_ICONES = {len(noms)}', '};', '']; open(R + '/source/icones.h', 'w').write('\n'.join(h)); open(R + '/gfx/icones/icones.t3s', 'w').write('--atlas -f rgba4444 -z auto\n' + '\n'.join(n + '.png' for n in noms) + '\n')
print(len(noms), 'icônes ; ensuite : tex3ds -i gfx/icones/icones.t3s -o romfs/icones.t3x')
