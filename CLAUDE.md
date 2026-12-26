# RzParty 3DS : consignes de travail

- Adaptation 3DS de RzParty (dépôt `RzParty`, TypeScript). Les règles viennent de là : relire le mini-jeu d'origine avant de le porter.
- `source/moteur.*` reste en C pur : il doit passer `make test` sur PC et servira au sans-fil local.
- Textes en français. Univers original : aucun nom ni image de Nintendo.
- Cible : Old 3DS. Dans l'interface, dessiner les ronds avec `ovale` / `disque2` (pas `C2D_DrawCircleSolid`, qui change d'état à chaque appel).
- Après avoir modifié un `C3D_TexEnv` déjà dessiné, reprendre le pointeur avec `C3D_GetTexEnv`, sinon le réglage n'est pas renvoyé.
- Essais : `make SUF=_robot DEF="-DROBOT=<0 à 7, ou -1> -DJOUEURS=4 -DHUMAINS=1 -DACCEL=2"` joue tout seul dans l'émulateur Azahar.
- En ligne : aucun changement côté serveur. Un mini-jeu ajouté dans `moteur.c` doit aussi l'être dans `ligne.c` (`IDS`, `mini`, `prive`, `ligneJoue`), puis passer `tests/enligne.sh` contre la version du site et la dernière.
- TLS : les autorités acceptées sont dans `racines.h`. Pour un essai avec un certificat maison : `DEF='-DRACINE_TEST=...'`.
- Publication : changer `version.txt` et ajouter une partie `## x.y.z` dans `nouveautes.md`. La première release se lance à la main (onglet Actions).
- Pas de mise à jour native (`maj_natives` à false) : elle n'est pas prise en compte sur la vraie console.
- Après chaque livraison : liste numérotée à tester, et demander le retour.
