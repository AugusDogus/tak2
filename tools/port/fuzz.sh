#!/bin/sh
# fuzz.sh SEED FRAMES LEVEL...: random-input robustness run per level (warp at 2400, TAK2_FUZZ input from 3000): reports crashes, halts and the last frame. Logs: build/port/fuzz/<LEVEL>_<SEED>.log
export TAK2_FAST_CLOCK=1
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
SEED="$1"; FR="$2"; shift; shift
mkdir -p build/port/fuzz
for L in "$@"; do
  TAK2_FUZZ="$SEED:3000" TAK2_TAKPOS=500 TAK2_CRASHBT=1 ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --fast-clock --frames "$FR" --goto-level "$L" 2400 $B > "build/port/fuzz/${L}_$SEED.log" 2>&1
  RC=$?
  echo "$L seed $SEED: rc=$RC $(grep -E 'result' build/port/fuzz/${L}_$SEED.log | cut -c1-90) $(grep -c 'takpos' build/port/fuzz/${L}_$SEED.log) pos-lines last: $(grep takpos build/port/fuzz/${L}_$SEED.log | tail -1 | awk '{print $6,$7,$8}')"
done
