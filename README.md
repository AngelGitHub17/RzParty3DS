# RzParty 3DS

[RzParty](https://github.com/AngelGitHub17/RzParty), le jeu de fête entre copains, adapté à la Nintendo 3DS. Un jeu de DidiKaria, NounoursCorp.

![Aperçu](conception/apercu.png)

- **Jouer** : seul contre les bots ou à plusieurs sur une seule console, de 2 à 8 joueurs.
- **Écran du haut** : avatars et décors en 3D, avec relief. **Écran du bas** : tout se joue au stylet, et presque tout aux boutons.
- **Sauvegarde** : `sdmc:/3ds/RzParty/sauvegarde.bin`.

## Installer

Il faut une 3DS avec Luma3DS : le `.cia` s'installe avec FBI, le `.3dsx` se copie dans `/3ds/` sur la carte SD.

## Organisation

| Fichier | Rôle |
| --- | --- |
| `source/moteur.c` | Règles, bots et mini-jeux, en C pur (sans rien de la 3DS) |
| `source/rendu.c`, `avatar.c`, `scenes.c` | 3D : formes, avatars, décors et textes du haut |
| `source/ui.c`, `ecrans.c` | Boutons, menus et commandes du bas |
| `source/son.c`, `sauve.c` | Musiques, bruitages et sauvegarde |
| `outils/sons.py`, `outils/images.py` | Fabriquent les sons, l'icône et la bannière |
| `tests/test.c` | Joue 1 500 parties sans écran et vérifie les règles (`make test`) |

`make` compile (devkitARM), `cia/faire_cia.sh base` fabrique le `.cia` (makerom).

## Et ensuite

1. Rejoindre un salon de rzparty.fr depuis la 3DS.
2. Partie à plusieurs 3DS en sans-fil local.
3. Les autres mini-jeux et modes de RzParty, par fournées.
