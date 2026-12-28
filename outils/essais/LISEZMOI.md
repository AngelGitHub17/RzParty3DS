Scripts d'essai utilisés pendant la création. Ils supposent deux conteneurs Docker : `dk` (devkitpro/devkitarm) et `az` (linuxserver/azahar), un écran virtuel `Xvfb :8` de 820 x 1000, et un dossier `home` pour l'émulateur dans `$ESSAIS`. `$JEU` est la copie du dépôt.

- `voir.sh sortie.png 16 17:2 M10` : filme des mini-jeux (numéro, puis accélération) ou des modes (`M` et leur numéro), une ligne par jeu.
- `clic.sh jeu.3dsx dossier "160,34,3 60,178,2"` : clique sur l'écran du bas et photographie après chaque clic.
- `emu.sh jeu.3dsx durée intervalle dossier` : photographie à intervalle régulier.
