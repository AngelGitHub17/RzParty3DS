#!/bin/bash
# clic.sh jeu.3dsx dossier "x,y,attente ..." : clique sur l'écran du bas (coordonnées 3DS) et photographie après chaque clic
J=$(realpath $1); O=$2; rm -rf $O; mkdir -p $O; H=${ESSAIS:-/home/claude/outils3ds}/home; docker exec az pkill -9 -f "AppRun|bin/azahar"; sleep .5
docker exec -d -e DISPLAY=:8 -e HOME=$H -e XDG_CONFIG_HOME=$H/config -e XDG_DATA_HOME=$H/data -e LIBGL_ALWAYS_SOFTWARE=1 -e QT_QPA_PLATFORM=xcb az sh -c "/opt/azahar/AppRun $J > /home/claude/logs/az.log 2>&1"
sleep ${T0:-12}; ./fen.sh; sleep 1; n=0; shot() { n=$((n+1)); ffmpeg -loglevel error -f x11grab -draw_mouse 0 -video_size 820x1000 -i :8 -frames:v 1 -q:v 3 $O/$(printf %03d $n).jpg </dev/null; }; shot
for c in $3; do IFS=, read x y w <<<"$c"; docker exec -e DISPLAY=:8 az sh -c "xdotool mousemove $((250+x)) $((487+y)); sleep .15; xdotool mousedown 1; sleep .35; xdotool mouseup 1"; sleep ${w:-1.5}; shot; done
docker exec az pkill -9 -f "AppRun|bin/azahar"; echo $n
