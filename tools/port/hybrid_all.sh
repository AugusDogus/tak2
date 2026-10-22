#!/bin/sh
export TAK2_FAST_CLOCK=1   # the scripted routes are timed against the legacy clock (game time 3x fast); see docs/port/overnight.md
# hybrid_all.sh : scan -> generate -> build -> live-verify (the whole step 6 pipeline); prints the count of natively running functions
cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH"
python3 tools/port/hybrid_scan.py || exit 1
python3 tools/port/gen_overrides.py --list build/port/hybrid_scan.tsv | tail -1
cmake -S runtime -B build/port/rt >/dev/null 2>&1
cmake --build build/port/rt --target tak2 2>&1 | grep -E "error|^FAILED" -A3 | head -20
cp -f build/port/rt/tak2_new build/port/rt/tak2_cycle && export TAK2_BIN=build/port/rt/tak2_cycle   # private copy: the pipeline never touches build/port/rt/tak2 (a session may be running)
# every fn_/lbl_ symbol the generated host code references must be defined (otherwise it is bound at run time and crashes)
nm -g --defined-only build/port/rt/libhostfn.a 2>/dev/null | awk '$2 ~ /[TDBS]/ {print $3}' | sort -u > build/port/hostfn_def.txt
nm -u build/port/rt/libhostfn.a 2>/dev/null | grep -E "^ *_(lbl_|fn_|host_|AI|AR|DC|DVD|OS|VI|PAD|GX|__builtin)" | awk '{print $1}' | sort -u > build/port/hostfn_und.txt
UNRES=$(comm -13 build/port/hostfn_def.txt build/port/hostfn_und.txt | wc -l)
echo "unresolved host symbols: $UNRES"
[ "$UNRES" != "0" ] && comm -13 build/port/hostfn_def.txt build/port/hostfn_und.txt | head -5
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
P="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3 --press 3800:SUP:300 --press 4200:SRIGHT:200"
${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --frames 5000 --fast-clock --verify-overrides $P 2>&1 | grep -E "verification|result|halt"
awk -F'\t' '{print $2}' build/port/hybrid_verify.tsv | sort | uniq -c
