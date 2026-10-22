#!/bin/sh
# ovdiff.sh SEED [NAME...]: for each save state (default: all L_<level> states), run 3000 frames of random input (TAK2_FUZZ) from the state with host overrides ON and OFF and compare
# Tak's position every 100 frames and the final screenshot. Any level where the two differ has a bad override (bisect with ddmin.py / tools/port/ovdiff_bisect.sh).
# Output: one line per level: SAME or DIFF (first differing sample / mean pixel difference); logs and shots in build/port/ovdiff/.
cd "$(dirname "$0")/../.."
BIN="${TAK2_BIN:-build/port/rt/tak2}"
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
SEED="${1:-1}"; shift
[ $# -eq 0 ] && set -- $(ls build/port/states | sed -n 's/^\(L_.*\)\.t2state$/\1/p')
mkdir -p build/port/ovdiff
for n in "$@"; do
  S="build/port/states/$n.t2state"; [ -f "$S" ] || { echo "$n: no state"; continue; }
  case "$n" in L_*) CLK="--fast-clock"; export TAK2_FAST_CLOCK=1;; *) CLK=""; unset TAK2_FAST_CLOCK;; esac
  F0=$([ "${n#L_}" != "$n" ] && echo 3300 || echo 3700); F1=$((F0 + 3000))
  for mode in on off; do
    OV="--overrides"; [ $mode = off ] && OV=""
    for try in 1 2 3; do
    TAK2_FUZZ="$SEED:$((F0 + 20))" TAK2_TAKPOS=100 $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" $OV $CLK --frames $((F1 + 5)) --load-state "$S" \
      --screenshot "build/port/ovdiff/${n}_${mode}_%05d.png" --shot-frames $F1 > "build/port/ovdiff/${n}_${mode}.log" 2>&1
    grep -q "^result:" "build/port/ovdiff/${n}_${mode}.log" && break   # Aurora occasionally aborts while tearing down the GPU device: retry
    done
    grep takpos "build/port/ovdiff/${n}_${mode}.log" | awk '{print $2,$6,$7,$8}' > "build/port/ovdiff/${n}_${mode}.pos"
  done
  R=$(PYTHONPATH=.venv/lib/python3.14/site-packages python3 - "$n" "$F1" <<'P'
import sys
from PIL import Image, ImageChops
from PIL import ImageStat
n, f1 = sys.argv[1], int(sys.argv[2])
a = open('build/port/ovdiff/%s_on.pos' % n).read().split('\n'); b = open('build/port/ovdiff/%s_off.pos' % n).read().split('\n')
first = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), None)
try:
    ia = Image.open('build/port/ovdiff/%s_on_%05d.png' % (n, f1)).convert('RGB'); ib = Image.open('build/port/ovdiff/%s_off_%05d.png' % (n, f1)).convert('RGB')
    d = sum(ImageStat.Stat(ImageChops.difference(ia, ib)).mean) / 3.0
except Exception as e: d = -1
print('SAME' if first is None and d >= 0 and d < 0.5 else 'DIFF', 'pos-first-diff=%s' % (a[first].split()[0] if first is not None else '-'), 'image-diff=%.2f' % d, 'samples=%d' % len(a))
P
)
  echo "$n: $R"
done
