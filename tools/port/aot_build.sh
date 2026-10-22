#!/bin/sh
# aot_build.sh [N]: profile a few levels (warp tour), pick the N hottest guest functions (default 800) and translate them ahead of time into runtime/aot/
# (derived from the DOL, gitignored). Rebuild the runtime afterwards: cmake -S runtime -B build/port/rt && cmake --build build/port/rt --target tak2
cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH"
N="${1:-800}"; ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
for L in ST1D1 ST1N2 ST2RWB ST2RAA DRMFORT ST1D3; do
  TAK2_PROF=1 TAK2_PROF_OUT=build/port/prof_$L.tsv ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --no-aot --frames 4600 --goto-level $L 2400 $B >/dev/null 2>&1
done
python3 - "$N" <<'P'
import glob, collections, sys
N = int(sys.argv[1]); tot = collections.Counter(); files = glob.glob('build/port/prof_*.tsv')
for f in files:
    d = {}
    for l in open(f): a, c = l.split('\t'); d[int(a, 16)] = int(c)
    s = sum(c for a, c in d.items() if a != 0x801A32C8)      # VIWaitForRetrace is the idle wait
    for a, c in d.items():
        if a != 0x801A32C8: tot[a] += c / s
open('docs/port/aot_list.txt', 'w').write(''.join('%08X\n' % a for a, c in tot.most_common(N)))
P
python3 tools/port/aot.py docs/port/aot_list.txt --out runtime/aot --per-file 6
