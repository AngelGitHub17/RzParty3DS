#!/bin/bash
# place la fenêtre de l'émulateur : écran du haut en 210,247, écran du bas en 250,487
docker exec -e DISPLAY=:8 az sh -c 'for i in $(xdotool search --onlyvisible --name "Azahar"); do xdotool windowmove $i 210 225; xdotool windowsize $i 400 532; done'
