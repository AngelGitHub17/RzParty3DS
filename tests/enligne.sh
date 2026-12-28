#!/bin/bash
# tests/enligne.sh http://127.0.0.1:5555 : une partie en ligne par mini-jeu, en même temps, contre un serveur RzParty local.
cd "$(dirname "$0")/.."; gcc -std=gnu11 -D_GNU_SOURCE -g -fsanitize=address,undefined -Wall tests/enligne.c source/{moteur,jeux2,modes,modes2,plateau,voyage,ile,kermesse,soiree,questions,donnees,ligne,json,liaison}.c -lm -lpthread -o /tmp/enligne || exit 1
for k in ${2:-$(seq 0 38)}; do (/tmp/enligne "$1" cree $k J$k >/tmp/en$k.txt 2>&1; echo "code $?" >>/tmp/en$k.txt) & done; wait; for k in ${2:-$(seq 0 38)}; do cat /tmp/en$k.txt; done
