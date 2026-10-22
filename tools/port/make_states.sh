#!/bin/sh
# make_states.sh [NAME...]: create save states under build/port/states/ (34 MB each, not committed).
#   dream_start   real clock, dream tutorial arena with control (frame 3700)
#   first_world   real clock, after the tutorial + cutscene, Tak controllable in the first dream world (frame 14000, driven by the TAK2_BOT driver)
#   L_<LEVEL>     --fast-clock, level LEVEL right after a warp (frame 3300)   (LEVEL = ST1D1 ST1D2 ... FINAL)
# Load with the SAME clock mode and options: real clock: tools/port/dream_real.sh FRAMES --load-state FILE ; fast clock levels: add --fast-clock --goto-level... NOT needed, just --load-state.
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
mkdir -p build/port/states
B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
LEVELS="ST1D1 ST1D2 ST1D3 ST1N2 ST1N3 ST1N4 ST1RR1 ST1RR2 ST2MJINT ST2RAA ST2RAB ST2RR3 ST2RWA ST2RWB ST2RWC DRMFORT DRMTWR PLNTRM1A PLNTRM1B FINAL"
[ $# -eq 0 ] && set -- dream_start first_world $(for l in $LEVELS; do echo L_$l; done)
for n in "$@"; do
  case "$n" in
    dream_start) tools/port/dream_real.sh 3705 --save-state build/port/states/dream_start.t2state:3700 >/dev/null 2>&1 ;;
    first_world) TAK2_BOT="3800:-864.6:15.35:0.3:40" tools/port/dream_real.sh 14005 --save-state build/port/states/first_world.t2state:14000 >/dev/null 2>&1 ;;
    L_*) L="${n#L_}"; TAK2_FAST_CLOCK=1 ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --fast-clock --frames 3305 --goto-level "$L" 2400 $B --save-state "build/port/states/$n.t2state:3300" >/dev/null 2>&1 ;;
  esac
  [ -s "build/port/states/$n.t2state" ] && echo "$n: $(ls -la build/port/states/$n.t2state | awk '{print $5}') bytes" || echo "$n: FAILED"
done
