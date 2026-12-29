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
- Succès : les compteurs sont dans `Sauvegarde.reserve + 64`, 24 octets par personnage (`Compteurs`, `succes.h`) ; ne pas changer leur forme. Nouveau succès : à la fin de `SUCCES`, comme sur le site. Pour les voir : `-DSUCC=0` (écrans) ou `-DSUCC=1` (une partie d'un personnage neuf).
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

1. `moteur.h` : son nom à la fin de `Mode` ; `etats.h` : son état, dans l'union `Etats` (`P.x`).
2. `modes.c` : sa fiche dans `MODES`. Les règles vont dans un fichier à elles ou dans `modes2.c` (`outilsmodes.h` a les pièces communes), et sa ligne `{debut, tick, joue, resultat, suite}` dans `MODEX`.
3. Réponse secrète : `demandeA` et `T->secret` font passer la console. Texte : `tableEcrit`. Dessin : `tableEncre`, traits de 50 points au plus.
4. `ecrans4.c` ou `ecrans5.c` : écran du bas, du haut, sons (`sonsTable2`) ; `ecrans3.c` : `COUL_MODE`, `ORDRE`, `modeScore` ; `scenes4.h` pour un décor 3D (`SC_RIEN` si l'écran du haut est tout en 2D).
5. `ligne4.h` : identifiants, réglage, lecture de l'état, action.
6. `tests/table.h` : ce qu'un humain peut y faire. Augmenter `PROTO`. Puis `make test` et `tests/modes_enligne.sh`.

Voir un mode à plusieurs consoles avec un seul émulateur : `-DFAUX`. Une Soirée : `-DSOIR`. Jouer une étape à la main : `-DLAISSE=<phase>`, avec `outils/essais/glisse.sh`.
