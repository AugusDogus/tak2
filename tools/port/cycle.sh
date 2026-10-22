#!/bin/sh
# cycle.sh: the two-hourly cycle. merge first-build -> matching check -> extend the candidate list with new units -> scan -> portify -> rescan -> generate/build/verify (hybrid_all, verify_all)
# -> regress.sh -> bad_report -> exec-mode profile. Log: build/port/cycle.out. Stops (exit 1) when the matching build breaks.
cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH"
log() { echo "[$(date +%H:%M)] $*"; }
git merge first-build -m "Merge first-build (port cycle)

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>" >/dev/null 2>&1 || { log "merge conflict"; exit 1; }
tools/port/check_quick.sh 2>&1 | tail -2 | tee build/port/cycle_check.txt
grep -q "main.dol: OK" build/port/cycle_check.txt || { log "MATCHING BUILD BROKEN"; exit 1; }
ls src/game | sed 's/\.cpp$//' | grep -E '^fn_[0-9A-F]{8}$' | sort > /tmp/cy_all.txt
sort build/port/hybrid_candidates.txt > /tmp/cy_old.txt
comm -13 /tmp/cy_old.txt /tmp/cy_all.txt >> build/port/hybrid_candidates.txt
log "candidates: $(wc -l < build/port/hybrid_candidates.txt)"
python3 tools/port/hybrid_scan.py | tail -1
python3 tools/port/portify_batch.py | tail -1 &
PB=$!
( while kill -0 $PB 2>/dev/null; do sleep 300; kill -0 $PB 2>/dev/null && tools/port/kill_tree.sh $PB wibo; done ) &   # wibo occasionally hangs inside a compile: kill it every 5 min while portify runs (score.py retries are cheap)
wait $PB
tools/port/check_quick.sh 2>&1 | tail -2 | tee build/port/cycle_check2.txt
grep -q "main.dol: OK" build/port/cycle_check2.txt || { log "MATCHING BUILD BROKEN after portify"; exit 1; }
tools/port/hybrid_all.sh > build/port/hybrid_all.out 2>&1; tail -4 build/port/hybrid_all.out
export TAK2_BIN=build/port/rt/tak2_cycle
tools/port/verify_all.sh reset > build/port/verify_all.out 2>&1; tail -2 build/port/verify_all.out
python3 tools/port/bad_report.py | tail -1
tools/port/regress.sh | tail -1
B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
TAK2_PROF=1 ${TAK2_BIN:-build/port/rt/tak2} --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "${TAK2_ISO:-orig/G2FE78/game.iso}" --overrides --fast-clock --frames 4500 --goto-level ST1D1 2400 $B 2>&1 | grep -E "^\[prof\] [0-9]+ samples"
git add -A src docs runtime tools; git commit -qm "Port: cycle results" >/dev/null
log "cycle done"
