#!/bin/sh
# dream_bot.sh FRAMES [extra tak2 args]: play the dream tutorial (ST1N1) with the closed-loop input driver (TAK2_BOT): boot with the real clock, walk Tak to the cage, break it, beat the dummies.
cd "$(dirname "$0")/.."/..
export TAK2_BOT="${TAK2_BOT:-3800:-864.6:15.35:0.3:40}"
F="${1:-9000}"; shift; exec tools/port/dream_real.sh "$F" "$@"
