#!/bin/bash
# emu.sh jeu.3dsx durée intervalle dossier : lance le jeu et capture la fenêtre à intervalle régulier
J=$(realpath $1); O=$4; rm -rf $O; mkdir -p $O; H=${ESSAIS:-/home/claude/outils3ds}/home
docker exec az pkill -9 -f "AppRun|bin/azahar" 2>/dev/null; sleep .5
docker exec -d -e DISPLAY=:8 -e HOME=$H -e XDG_CONFIG_HOME=$H/config -e XDG_DATA_HOME=$H/data -e LIBGL_ALWAYS_SOFTWARE=1 -e QT_QPA_PLATFORM=xcb az sh -c "/opt/azahar/AppRun $J > /home/claude/logs/az.log 2>&1"
ffmpeg -loglevel error -f x11grab -draw_mouse 0 -video_size 820x1000 -framerate 10 -i :8 -t $2 -vf fps=1/$3 -q:v 3 $O/%03d.jpg </dev/null
docker exec az pkill -9 -f "AppRun|bin/azahar"; ls $O | wc -l
