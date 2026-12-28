# RzParty 3DS : consignes de travail

- Adaptation 3DS de RzParty (dépôt `RzParty`, TypeScript). Les règles viennent de là : relire le mini-jeu d'origine avant de le porter.
- `source/moteur.*` reste en C pur : il doit passer `make test` sur PC et sert au sans-fil local.
- Textes en français. Univers original : aucun nom ni image de Nintendo.
- Cible : Old 3DS. Dans l'interface, dessiner les ronds avec `ovale` / `disque2` (pas `C2D_DrawCircleSolid`, qui change d'état à chaque appel).
- Après avoir modifié un `C3D_TexEnv` déjà dessiné, reprendre le pointeur avec `C3D_GetTexEnv`, sinon le réglage n'est pas renvoyé.
- **La version web et la version 3DS avancent ensemble** : `docs/PARITE.md` dit où on en est, à mettre à jour à chaque livraison.
- Essais : `make SUF=_robot DEF="-DROBOT=<numéro du mini-jeu, ou -1> -DJOUEURS=4 -DHUMAINS=1 -DACCEL=2"` joue tout seul dans l'émulateur Azahar ; `-DMODE=<numéro du mode>` pour un mode. `make` ne voit pas qu'un réglage change : effacer `build_robot/main.o` avant. `outils/essais/` : filmer un jeu (`voir.sh`) ou cliquer dans l'émulateur (`clic.sh`).
- En ligne : aucun changement côté serveur. Un mini-jeu ajouté doit aussi l'être dans `IDS` (`ligne.c`) et `ligne2.h` (`mini2`, `prive2`, `ligneJoue2`), un mode dans `ligne3.h`, puis passer `tests/enligne.sh` ou `tests/modes_enligne.sh` contre la version du site et la dernière.
- Sans-fil : `partage.c` copie toute la `Partie` d'une console à l'autre. Dès que `Partie`, `Mini` ou un paquet change, augmenter `PROTO` dans `partage.h`. `partieJoue` doit rester sans hasard pour le joueur : l'invité la rejoue chez lui en attendant l'hôte.
- Deux émulateurs Azahar se relient par une salle locale (`azahar --room`), avec un pseudo et un `sysdata/mac.txt` différents.
- `Sauvegarde` a de la place d'avance (96 mini-jeux, 48 modes, 256 octets) : ajouter un jeu ou un mode n'y change rien. Toujours ajouter à la fin de `MiniId` et de `Mode`, jamais au milieu.
- TLS : les autorités acceptées sont dans `racines.h`. Pour un essai avec un certificat maison : `DEF='-DRACINE_TEST=...'`.
- Publication : changer `version.txt` et ajouter une partie `## x.y.z` dans `nouveautes.md`. La première release se lance à la main (onglet Actions).
- Pas de mise à jour native (`maj_natives` à false) : elle n'est pas prise en compte sur la vraie console.
- Après chaque livraison : liste numérotée à tester, et demander le retour.

## Ajouter un mini-jeu

1. `moteur.h` : son nom à la fin de `MiniId`, et dans `Mini` les champs qui manquent.
2. `moteur.c` : sa fiche dans `FICHES` (nom, règles, commandes).
3. `jeux2.c` : le trio début, tick, joue, et sa ligne dans `JEUX2`. Un jeu « un seul appui au bon moment » passe plutôt par `minuteur`, `pointsAppui`, `dureeAppui` et `appuiTour` dans `moteur.c`.
4. `ecrans2.c` : `bas2` (tactile), `haut2` (panneau du haut), `pastille2` (score).
5. `scenes.c` : sa couleur dans `COUL_MINI` ; `scenes2.h` : son décor, ou rien pour l'estrade.
6. `sauve.c` : l'unité du record (`U`), et `petit()` si le plus petit gagne.
7. `ligne.c` et `ligne2.h` : identifiant, état public, données privées, action.
8. `tests/joueur2.h` : comment un humain y joue. Augmenter `PROTO`. Puis `make test` et `tests/enligne.sh`.

## Ajouter un mode

1. `moteur.h` : son nom à la fin de `Mode`, ses champs dans `Table`.
2. `modes.c` : sa fiche dans `MODES`, puis début, résultat d'un mini-jeu, suite, tick, action, branchés dans les cinq fonctions du bas.
3. `ecrans3.c` : `COUL_MODE`, `tableBas`, `tableHaut`, `modeScore`.
4. `ligne3.h` : identifiants, réglage, `tableLit`, `ligneTable`.
5. `tests/table.h` : ce qu'un humain peut y faire. Augmenter `PROTO`. Puis `make test` et `tests/modes_enligne.sh`.
