#!/bin/sh
# cyc8.sh: verification without going live (TAK2_VERIFY_NOLIVE), 4 parallel groups with their own state files (22 save states + the user tape + boot route/level warps),
# merged; then enabled list merge, smoke (boot, tape replay, levels, tape end position), report, ovdiff, regress
cd "$(dirname "$0")/.."/..
export PATH="$PWD/.venv/bin:$PATH" TAK2_BIN=build/port/rt/tak2_cycle TAK2_VERIFY_NOLIVE=1
export VERIFY_BOOT_SECS=${VERIFY_BOOT_SECS:-1500} VERIFY_LEVEL_SECS=${VERIFY_LEVEL_SECS:-300} VERIFY_STATE_SECS=${VERIFY_STATE_SECS:-300}
log() { echo "[$(date +%H:%M)] $*"; }
cp -f build/port/rt/tak2_new build/port/rt/tak2_cycle; codesign -s - -f build/port/rt/tak2_cycle 2>/dev/null
mkdir -p build/port/vs; rm -f build/port/vs/*
grp() { g=$1; shift; TAK2_VERIFY_STATE=build/port/vs/$g.tsv TAK2_VERIFY_ENABLED_OUT=build/port/vs/${g}_en.txt NO_MERGE=1 tools/port/verify_states.sh "$@" > build/port/vs/$g.out 2>&1; }
log "verify: 4 groups"
grp A L_ST1D1 L_ST1D2 L_ST1D3 L_ST1N2 L_ST1N3 L_ST1N4 L_ST1RR1 L_ST1RR2 &
grp B L_ST2MJINT L_ST2RAA L_ST2RAB L_ST2RR3 L_ST2RWA L_ST2RWB L_ST2RWC L_FINAL &
grp C L_DRMFORT L_DRMTWR L_PLNTRM1A L_PLNTRM1B dream_start first_world tape &
( TAK2_VERIFY_STATE=build/port/vs/E.tsv TAK2_VERIFY_ENABLED_OUT=build/port/vs/E_en.txt tools/port/verify_all.sh > build/port/vs/E.out 2>&1 ) &
wait
python3 tools/port/merge_states.py build/port/verify_state.tsv build/port/vs/A.tsv build/port/vs/B.tsv build/port/vs/C.tsv build/port/vs/E.tsv
cp build/port/hybrid_verify.tsv build/port/hybrid_verify_final.tsv
python3 tools/port/merge_enabled.py
log "smoke"; SMOKE_JOBS=4 python3 tools/port/smoke_par.py
wc -l runtime/overrides_enabled.txt
python3 tools/port/bad_report.py | tail -1
tools/port/ovdiff.sh 2 > build/port/ovdiff2.txt 2>&1; cat build/port/ovdiff2.txt
tools/port/regress.sh | tail -1
log CYC8-DONE
