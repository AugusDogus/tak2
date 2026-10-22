#!/bin/sh
export TAK2_FAST_CLOCK=1   # the scripted routes are timed against the legacy clock (game time 3x fast); see docs/port/overnight.md
# verify_all.sh [reset]: live-verify the host overrides on the boot route and on a walk through every level (warp), accumulating results in
# build/port/verify_state.tsv (a failure is final, passes add up across runs). Writes build/port/verify_enabled.txt (merged into runtime/overrides_enabled.txt by the cycle, never directly) and build/port/hybrid_verify.tsv.
cd "$(dirname "$0")/.."/..
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
export TAK2_VERIFY_STATE=${TAK2_VERIFY_STATE:-build/port/verify_state.tsv} TAK2_VERIFY_NOLIVE=1
[ "$1" = "reset" ] && rm -f "$TAK2_VERIFY_STATE"
B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
W="--press 3000:SUP:300 --press 3400:SRIGHT:100 --press 3550:A:4 --press 3700:SUP:200"
perl -e 'alarm shift; exec @ARGV' ${VERIFY_HARD_SECS:-4200} ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --seconds ${VERIFY_BOOT_SECS:-3000} --frames 5000 --fast-clock --verify-overrides $B --press 3800:SUP:300 --press 4200:SRIGHT:200 2>&1 | grep -E "verification|result"
for L in ST1D1 ST1D2 ST1D3 ST1N2 ST1N3 ST1N4 ST1RR1 ST1RR2 ST2MJINT ST2RAA ST2RAB ST2RR3 ST2RWA ST2RWB ST2RWC DRMFORT DRMTWR PLNTRM1A PLNTRM1B FINAL; do
  echo "== $L"
  perl -e 'alarm shift; exec @ARGV' ${VERIFY_HARD_SECS:-4200} ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --seconds ${VERIFY_LEVEL_SECS:-900} --frames 3900 --fast-clock --verify-overrides --goto-level $L 2400 $B $W 2>&1 | grep -E "verification|result"
done
