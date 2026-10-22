#!/bin/sh
export TAK2_FAST_CLOCK=1   # the scripted routes are timed against the legacy clock (game time 3x fast); see docs/port/overnight.md
# tour.sh LEVEL...: boot to the dream (frame 2400), warp to each level in its own run and screenshot 300/600/900 frames later into build/port/tour/<LEVEL>_N.png
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
mkdir -p build/port/tour
for L in "$@"; do
  ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" ${TOUR_OPTS:---overrides} --frames 3400 --goto-level "$L" 2400 --screen-log --fast-clock \
    --screenshot "build/port/tour/${L}_%04d.png" --shot-frames 2700,3000,3300 $B > "build/port/tour/$L.log" 2>&1
  echo "$L: $(grep -E 'result' build/port/tour/$L.log | cut -c1-100)"
done
