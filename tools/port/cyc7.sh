#!/bin/sh
# cyc7.sh: the pipeline once, no merge: candidates -> scan -> portify (+hash check) -> rescan -> generate -> build -> symbol check -> cyc6 (verify with watchdog, merge, smoke, report, ovdiff, regress)
cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH" SCAN_JOBS=${SCAN_JOBS:-2}
log() { echo "[$(date +%H:%M)] $*"; }
if [ -z "$SKIP_PORTIFY" ]; then
ls src/game | sed 's/\.cpp$//' | grep -E '^fn_[0-9A-F]{8}$' | sort > /tmp/cy_all.txt
sort build/port/hybrid_candidates.txt > /tmp/cy_old.txt
comm -13 /tmp/cy_old.txt /tmp/cy_all.txt >> build/port/hybrid_candidates.txt
log "candidates: $(wc -l < build/port/hybrid_candidates.txt)"
python3 tools/port/hybrid_scan.py | tail -1
cp build/port/hybrid_scan.tsv build/port/hybrid_scan_pre_portify.tsv
python3 tools/port/portify_batch.py | tail -1 &
PB=$!
( while kill -0 $PB 2>/dev/null; do sleep 300; kill -0 $PB 2>/dev/null && tools/port/kill_tree.sh $PB wibo; done ) &
WD=$!
wait $PB
kill $WD 2>/dev/null   # (a watcher left sleeping killed the linker of the hash check)
fi
tools/port/check_quick.sh 2>&1 | tail -3 | tee build/port/cycle_check2.txt; ! grep -q FAILED build/port/cycle_check2.txt
grep -q "not 100%: \[\]" build/port/cycle_check2.txt || { log "MATCHING BUILD BROKEN after portify"; exit 1; }
python3 tools/port/hybrid_scan.py | tail -1
python3 tools/port/gen_overrides.py --list build/port/hybrid_scan.tsv | tail -1
cmake -S runtime -B build/port/rt >/dev/null 2>&1
cmake --build build/port/rt --target tak2 -j3 2>&1 | grep -E "error|^FAILED" -A3 | head -20
cp -f build/port/rt/tak2_new build/port/rt/tak2_cycle; codesign -s - -f build/port/rt/tak2_cycle 2>/dev/null
nm -g --defined-only build/port/rt/libhostfn.a 2>/dev/null | awk '$2 ~ /[TDBS]/ {print $3}' | sort -u > build/port/hostfn_def.txt
nm -u build/port/rt/libhostfn.a 2>/dev/null | grep -E "^ *_(lbl_|fn_|host_|AI|AR|DC|DVD|OS|VI|PAD|GX|__builtin)" | awk '{print $1}' | sort -u > build/port/hostfn_und.txt
log "unresolved host symbols: $(comm -13 build/port/hostfn_def.txt build/port/hostfn_und.txt | wc -l)"
comm -13 build/port/hostfn_def.txt build/port/hostfn_und.txt | head -5
[ -n "$NO_CYC8" ] || tools/port/cyc8.sh   # NO_CYC8=1: stop before the live verification (run cyc8.sh separately when the game-process budget allows)
log CYC7-DONE
