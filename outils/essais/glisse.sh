#!/bin/bash
# comme clic.sh, avec des traits : "g:x1,y1:x2,y2:x3,y3" fait glisser le stylet
J=$(realpath $1); O=$2; rm -rf $O; mkdir -p $O; H=${ESSAIS:-/home/claude/outils3ds}/home; docker exec az pkill -9 -f "AppRun|bin/azahar"; sleep .5
docker exec -d -e DISPLAY=:8 -e HOME=$H -e XDG_CONFIG_HOME=$H/config -e XDG_DATA_HOME=$H/data -e LIBGL_ALWAYS_SOFTWARE=1 -e QT_QPA_PLATFORM=xcb az sh -c "/opt/azahar/AppRun $J > /home/claude/logs/az.log 2>&1"
sleep ${T0:-12}; ./fen.sh; sleep 1; n=0; shot() { n=$((n+1)); ffmpeg -loglevel error -f x11grab -draw_mouse 0 -video_size 820x1000 -i :8 -frames:v 1 -q:v 3 $O/$(printf %03d $n).jpg </dev/null; }; shot
xd() { docker exec -e DISPLAY=:8 az sh -c "$1"; }
for c in $3; do if [[ $c == g:* ]]; then s=""; p=0; px=; for a in $(tr : ' ' <<<"${c#g:}"); do IFS=, read x y <<<"$a"; if [ $p = 0 ]; then s="xdotool mousemove $((250+x)) $((487+y)); sleep .15; xdotool mousedown 1; sleep .2;"; else for k in 1 2 3 4 5 6; do s="$s xdotool mousemove $((250+px+(x-px)*k/6)) $((487+py+(y-py)*k/6)); sleep .07;"; done; fi; p=1; px=$x; py=$y; done; xd "$s sleep .15; xdotool mouseup 1"; sleep .4; shot
else IFS=, read x y w <<<"$c"; xd "xdotool mousemove $((250+x)) $((487+y)); sleep .15; xdotool mousedown 1; sleep .35; xdotool mouseup 1"; sleep ${w:-1.5}; shot; fi; done
docker exec az pkill -9 -f "AppRun|bin/azahar"; echo $n
