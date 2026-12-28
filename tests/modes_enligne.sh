#!/bin/bash
# tests/modes_enligne.sh http://127.0.0.1:5555 ["1 2 3"] : une partie en ligne par mode, contre un serveur RzParty local.
cd "$(dirname "$0")/.."; gcc -std=gnu11 -D_GNU_SOURCE -DESSAI -g -fsanitize=address,undefined -Wall -Wno-misleading-indentation tests/enligne.c source/{moteur,jeux2,modes,plateau,questions,ligne,json,liaison}.c -lm -lpthread -o /tmp/enligne-modes || exit 1
M=${2:-$(seq 1 10)}; for k in $M; do (MODE=$k timeout 1300 /tmp/enligne-modes "$1" cree 0 M$k >/tmp/mo$k.txt 2>&1; echo "code $?" >>/tmp/mo$k.txt) & done; wait; for k in $M; do cat /tmp/mo$k.txt; done
