#!/bin/sh
export TAK2_FAST_CLOCK=1   # the scripted routes are timed against the legacy clock (game time 3x fast); see docs/port/overnight.md
# run_shots.sh PREFIX FRAMES [tak2 options...] : hidden render, screenshots at FRAMES (comma list) into build/port/shots/PREFIX%04d.png
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
P="$1"; F="$2"; shift 2
LAST=$(echo "$F" | tr , "\n" | sort -n | tail -1); CAP=$((LAST + 400))   # always bound the run: a screenshot only fires on a frame that has a display copy
${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --native-ax --screenshot "build/port/shots/${P}%04d.png" --shot-frames "$F" --frames $CAP "$@" > build/port/run.out 2>&1
echo "exit $?"; grep -v "^\[WARN" build/port/run.out | tail -4 | cut -c1-200
