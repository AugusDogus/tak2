#!/bin/sh
export TAK2_FAST_CLOCK=1   # the scripted routes are timed against the legacy clock (game time 3x fast); see docs/port/overnight.md
# play.sh PREFIX FRAMES [extra tak2 options]: scripted route boot -> title -> main menu -> New Adventure (memory-card prompts answered "Continue Without Save")
F="$2"; P="$1"; shift 2; exec tools/port/run_shots.sh "$P" "$F" --press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3 --press 3500:DOWN:1 --press 3540:A:3 "$@"
