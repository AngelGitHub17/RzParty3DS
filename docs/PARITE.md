# Parité avec RzParty (site)

À tenir à jour à chaque livraison, dans les deux sens. Référence actuelle : RzParty 3DS 0.4.0 = RzParty 0.24.0 (commit `5b60fef`).

## Mini-jeux : 39 sur 39

Tous. Leurs identifiants web sont dans `IDS` (`source/ligne.c`), dans le même ordre que `MiniId` (`source/moteur.h`).

## Modes : 11 sur 23

| Mode du site | Sur 3DS | Remarque |
| --- | --- | --- |
| Survie, Jeu libre, Bataille, Parcours solo, Défis | oui | Parcours solo : 3 vies |
| Grande Roue, Paires cachées, Bingo des copains, Quiz entre amis, Tic-tac-boum | oui | |
| Plateau | oui | 30, 45 ou 60 cases. En ligne, tout plateau jusqu'à 180 cases s'affiche. Pas d'équipes ni de plateau personnalisé à créer depuis la console |
| La Grande Kermesse, Île aux défis, Tour du monde | non | les gros plateaux |
| Trios, Bateau d'équilibre | non | |
| Gribouillis, Baratin, Bombe à mots, Test d'amitié, L'intrus | non | clavier de la console ou dessin au stylet |
| Cris en folie, Cache-cache | non | demandent plusieurs appareils qui sonnent |
| Soirée RzParty | non | |

Dans un mode absent, la 3DS en ligne joue les mini-jeux et affiche un message pour le reste.

## Différences voulues

- À plusieurs sur une seule console, on passe la 3DS : les primes « au plus rapide » (3, 2, 1) se donnent alors selon le temps (`prime()` dans `jeux2.c`).
- Drôle de mouton : les grilles sont couchées (5 x 4 au lieu de 4 x 5), avec le même nombre de moutons.
- Bots de l'Alunissage et de la Course d'escargots : réglages changés, parce que « difficile » jouait moins bien que « facile ». La version web a gardé les anciens.
