# RzParty 3DS

[RzParty](https://github.com/AngelGitHub17/RzParty), le jeu de fête entre copains, adapté à la Nintendo 3DS. Un jeu de DidiKaria, NounoursCorp.

![Aperçu](conception/apercu.png)

- **Jouer** : seul contre les bots ou à plusieurs sur une seule console, de 2 à 8 joueurs.
- **En ligne** : la 3DS crée ou rejoint un salon de [rzparty.fr](https://rzparty.fr) (mode Survie), avec les PC et les téléphones.
- **Plusieurs 3DS** : jusqu'à 8 consoles en sans-fil local, sans Internet.
- **16 mini-jeux** : réflexes, calcul, mémoire, adresse.
- **Écran du haut** : avatars et décors en 3D, avec relief. **Écran du bas** : tout se joue au stylet, et presque tout aux boutons.
- **Sauvegarde** : `sdmc:/3ds/RzParty/sauvegarde.bin` (personnages, records) et `enligne.bin` (serveur, lien avec le site).

## Installer

Il faut une 3DS avec Luma3DS : le `.cia` s'installe avec FBI, le `.3dsx` se copie dans `/3ds/` sur la carte SD.

## Organisation

| Fichier | Rôle |
| --- | --- |
| `source/moteur.c` | Règles, bots et mini-jeux, en C pur (sans rien de la 3DS) |
| `source/rendu.c`, `avatar.c`, `scenes.c` | 3D : formes, avatars, décors et textes du haut |
| `source/ui.c`, `ecrans.c` | Boutons, menus et commandes du bas |
| `source/ligne.c` | Protocole de rzparty.fr : range l'état du serveur dans une `Partie`, affichée comme d'habitude |
| `source/partage.c` | Partie à plusieurs consoles : l'hôte envoie l'état, les autres l'affichent et renvoient leurs actions (C pur) |
| `source/sansfil.c` | Radio locale de la 3DS (service UDS) |
| `source/liaison.c`, `json.c` | TCP, TLS (mbedTLS), WebSocket, Socket.IO et lecture du JSON |
| `source/son.c`, `sauve.c` | Musiques, bruitages et sauvegarde |
| `outils/sons.py`, `outils/images.py` | Fabriquent les sons, l'icône et la bannière |
| `tests/test.c` | Joue 1 500 parties sans écran et vérifie les règles (`make test`) |
| `tests/partage.c` | Cinq consoles simulées, avec paquets perdus, veille et départ (`make test`) |
| `tests/enligne.sh` | Joue une vraie partie en ligne par mini-jeu contre un serveur RzParty local |

`make` compile (devkitARM), `cia/faire_cia.sh base` fabrique le `.cia` (makerom).

## Et ensuite

Les autres mini-jeux et modes de RzParty, par fournées.
