#!/bin/bash
# tests/modes_enligne.sh http://127.0.0.1:5555 ["1 2 3"] : une partie en ligne par mode, contre un serveur RzParty local. S = une soirée, E = Plateau en équipes et personnalisé.
cd "$(dirname "$0")/.."; gcc -std=gnu11 -D_GNU_SOURCE -DESSAI -g -fsanitize=address,undefined -Wall -Wno-misleading-indentation -Wno-format-truncation tests/enligne.c source/{moteur,jeux2,modes,modes2,plateau,voyage,ile,kermesse,soiree,questions,donnees,ligne,json,liaison}.c -lm -lpthread -o /tmp/enligne-modes || exit 1
une() { k=$1; m=$k; [ $k = S ] && { m=8; export SOIREE=1; }; [ $k = E ] && { m=10; export EQUIPES=2; }
	(MODE=$m timeout 3000 /tmp/enligne-modes "$U" cree 0 M$k >/tmp/mo$k.txt 2>&1; echo "code $?" >>/tmp/mo$k.txt) &
	if [ $k = 18 ] || [ $k = 19 ] || [ $k = 17 ] || [ $k = 11 ]; then sleep 2.5; c=$(grep -m1 -o "CODE ...." /tmp/mo$k.txt | cut -c6-); MODE=$m timeout 3000 /tmp/enligne-modes "$U" $c 0 B$k >/tmp/mob$k.txt 2>&1; echo "code $? (invité)" >>/tmp/mob$k.txt; fi; wait; }
U=$1; M=${2:-$(seq 1 22) S E}; for k in $M; do une $k & done; wait; for k in $M; do cat /tmp/mo$k.txt; [ -f /tmp/mob$k.txt ] && tail -3 /tmp/mob$k.txt; done
