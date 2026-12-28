# RzParty 3DS

[RzParty](https://github.com/AngelGitHub17/RzParty), le jeu de fête entre copains, adapté à la Nintendo 3DS. Un jeu de DidiKaria, NounoursCorp.

![Aperçu](conception/apercu.png)

- **Jouer** : seul contre les bots ou à plusieurs sur une seule console, de 2 à 8 joueurs.
- **En ligne** : la 3DS crée ou rejoint un salon de [rzparty.fr](https://rzparty.fr) avec les PC et les téléphones.
- **Plusieurs 3DS** : jusqu'à 8 consoles en sans-fil local, sans Internet.
- **39 mini-jeux**, les mêmes que le site : réflexes, calcul, mémoire, adresse.
- **23 modes**, tous ceux du site : Plateau, Grande Kermesse, Île aux défis, Tour du monde, Gribouillis, Baratin, Cache-cache... et la **Soirée RzParty**, qui en enchaîne plusieurs.
- **Écran du haut** : avatars et décors en 3D, avec relief. **Écran du bas** : tout se joue au stylet, et presque tout aux boutons.
- **Sauvegarde** : `sdmc:/3ds/RzParty/sauvegarde.bin` (personnages, records) et `enligne.bin` (serveur, lien avec le site).

## Installer

Il faut une 3DS avec Luma3DS : le `.cia` s'installe avec FBI, le `.3dsx` se copie dans `/3ds/` sur la carte SD.

## Organisation

| Fichier | Rôle |
| --- | --- |
| `source/moteur.c`, `jeux2.c` | Règles, bots et mini-jeux, en C pur (sans rien de la 3DS) |
| `source/modes.c`, `modes2.c`, `plateau.c`, `voyage.c`, `ile.c`, `kermesse.c`, `soiree.c` | Les modes : ce qui se joue entre deux mini-jeux, en C pur |
| `source/questions.c`, `donnees.c` | Questions, mots, cartes et plateaux, tirés du site par `outils/questions.py` et `outils/donnees.mts` |
| `source/rendu.c`, `avatar.c`, `scenes.c`, `scenes2.h`, `scenes3.h`, `scenes4.h` | 3D : formes, avatars, décors et textes du haut |
| `source/ui.c`, `ecrans.c`, `ecrans2.c` à `ecrans5.c` | Boutons, menus, commandes des mini-jeux et des modes |
| `source/ligne.c`, `ligne2.h`, `ligne3.h`, `ligne4.h` | Protocole de rzparty.fr : range l'état du serveur dans une `Partie`, affichée comme d'habitude |
| `source/partage.c` | Partie à plusieurs consoles : l'hôte envoie l'état, les autres l'affichent et renvoient leurs actions (C pur) |
| `source/sansfil.c` | Radio locale de la 3DS (service UDS) |
| `source/liaison.c`, `json.c` | TCP, TLS (mbedTLS), WebSocket, Socket.IO et lecture du JSON |
| `source/son.c`, `sauve.c` | Musiques, bruitages et sauvegarde |
| `outils/sons.py`, `images.py`, `icones.py`, `carte.py` | Fabriquent les sons, l'icône, la bannière, les icônes des jeux et la carte du monde |
| `tests/test.c` | Joue 1 500 parties sans écran et vérifie les règles (`make test`) |
| `tests/modes.c` | 240 parties de chaque mode (`make test`) |
| `tests/partage.c` | Cinq consoles simulées, avec paquets perdus, veille et départ (`make test`) |
| `tests/enligne.sh`, `modes_enligne.sh` | Jouent une vraie partie en ligne par mini-jeu et par mode contre un serveur RzParty local |

`make` compile (devkitARM), `cia/faire_cia.sh base` fabrique le `.cia` (makerom).

## Où en est l'adaptation

[docs/PARITE.md](docs/PARITE.md) dit ce qui existe déjà et ce qui manque, et comment faire avancer la version web et la version 3DS ensemble.

## Crédits

Les icônes des mini-jeux et des modes viennent de [Twemoji](https://github.com/jdecked/twemoji) (graphismes sous licence CC-BY 4.0), sauf les moutons, qui viennent de RzParty. Police Fredoka (licence OFL, dans `gfx/licences`).
