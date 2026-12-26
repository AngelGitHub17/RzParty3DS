#!/bin/bash
# tests/enligne.sh http://127.0.0.1:5555 : une partie en ligne par mini-jeu, en même temps, contre un serveur RzParty local.
cd "$(dirname "$0")/.."; gcc -std=gnu11 -D_GNU_SOURCE -g -fsanitize=address,undefined -Wall tests/enligne.c source/{moteur,ligne,json,liaison}.c -lm -lpthread -o /tmp/enligne || exit 1
for k in ${2:-0 1 2 3 4 5 6 7}; do (/tmp/enligne "$1" cree $k J$k >/tmp/en$k.txt 2>&1; echo "code $?" >>/tmp/en$k.txt) & done; wait; for k in ${2:-0 1 2 3 4 5 6 7}; do cat /tmp/en$k.txt; done
