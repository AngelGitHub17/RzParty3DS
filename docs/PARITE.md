# Parité avec RzParty (site)

À tenir à jour à chaque livraison, dans les deux sens. Référence actuelle : RzParty 3DS 0.6.0 = RzParty 0.25.0 (commit `d9618ff`).

## Mini-jeux : 39 sur 39

Tous. Leurs identifiants web sont dans `IDS` (`source/ligne.c`), dans le même ordre que `MiniId` (`source/moteur.h`).

## Modes : 23 sur 23, et la Soirée

| Mode du site | Sur 3DS | Remarque |
| --- | --- | --- |
| Survie, Jeu libre, Bataille, Parcours solo, Défis | oui | Parcours solo : 3 vies |
| Grande Roue, Paires cachées, Bingo des copains, Quiz entre amis, Tic-tac-boum | oui | |
| Plateau | oui | 30 à 100 cases, 2 à 4 équipes, plateau personnalisé |
| Grande Kermesse, Île aux défis, Tour du monde | oui | Île et Kermesse en 3D, Tour du monde sur une carte |
| Trios, Bateau d'équilibre, Test d'amitié, L'intrus | oui | |
| Gribouillis, Baratin, Bombe à mots | oui | feuille de dessin et clavier tactile dans `ecrans4.c` |
| Cris en folie, Cache-cache | oui | seulement à plusieurs 3DS ou en ligne |
| Soirée RzParty | oui | de 3 à 6 étapes |

Un mode ajouté au site après la 0.25.0 est inconnu de la 3DS : en ligne, elle joue ses mini-jeux et affiche un message pour le reste.

## Succès : 16 sur 16

Même liste, même ordre et mêmes récompenses que `packages/shared/src/succes.ts` (`source/succes.c`). Pour comparer : `npx tsx outils/succes.mts ../RzParty > /tmp/succes.txt`, puis `make test SITE_SUCCES=/tmp/succes.txt`. Un nouveau chapeau ou accessoire s'ajoute à la fin de `CHAPEAUX` ou `EXTRAS` (`ligne.c`), et se dessine dans `avatar.c` et `ui.c`.

## Différences voulues

- Les succès de la console et ceux du profil du site sont comptés à part. En ligne, le site retire d'un personnage les pièces que son profil du site n'a pas encore débloquées.
- À plusieurs sur une seule console, on passe la 3DS : les primes « au plus rapide » (3, 2, 1) se donnent alors selon le temps (`prime()` dans `jeux2.c`).
- Drôle de mouton : les grilles sont couchées (5 x 4 au lieu de 4 x 5), avec le même nombre de moutons.
- Modes à réponse secrète sur une seule console : un écran « Passe-lui la console » s'affiche avant chaque réponse (`T->secret`).
- Gribouillis sur une seule console : le mot est caché, le dessinateur touche le bandeau pour le relire, et valide lui-même qui a trouvé.
