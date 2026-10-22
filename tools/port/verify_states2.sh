#!/bin/sh
# verify_states2.sh [NAME...]: verify_states.sh with (1) a HARD wall-clock limit per run enforced by perl's alarm (a run that hangs at the state
# load, L_DRMTWR, otherwise sits forever: --seconds only counts advancing frames) and (2) every run's output kept in build/port/vsout/
# (<group>_<route>_<try>.out; VS_TAG names the group) so a crash without a backtrace can still be examined. Same routes, same env variables.
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
export TAK2_VERIFY_STATE=${TAK2_VERIFY_STATE:-build/port/verify_state.tsv} TAK2_VERIFY_ENABLED_OUT=${TAK2_VERIFY_ENABLED_OUT:-build/port/verify_enabled.txt} TAK2_VERIFY_NOLIVE=1
BIN="${TAK2_BIN:-build/port/rt/tak2_cycle}"
S=${VERIFY_STATE_SECS:-420}
TAG=${VS_TAG:-vs}
mkdir -p build/port/vsout
[ $# -eq 0 ] && set -- menu_fuzz1 menu_fuzz2 L_ST1D1 L_ST1D2 L_ST1D3 L_ST1N2 L_ST1N3 L_ST1N4 L_ST1RR1 L_ST1RR2 L_ST2MJINT L_ST2RAA L_ST2RAB L_ST2RR3 L_ST2RWA L_ST2RWB L_ST2RWC L_DRMFORT L_DRMTWR L_PLNTRM1A L_PLNTRM1B L_FINAL dream_start first_world tape
run_one() {
  n=$1; try=0
  while [ $try -lt 8 ]; do
    try=$((try + 1)); OUT=build/port/vsout/${TAG}_${n}_$try.out
    case $n in
      tape) CMD="--card --seconds ${VERIFY_TAPE_SECS:-1500} --frames 24120 --verify-overrides --replay docs/port/tapes/session_run1.t2rec"; HARD=2400; FASTENV="" ;;
      dream_start|first_world) CMD="--seconds $S --frames 20000 --verify-overrides --load-state build/port/states/$n.t2state --press 3200:A:4 --press 3600:A:4"; HARD=$((S + 600)); FASTENV="" ;;
      menu_extras*) CMD="--seconds $S --frames 30000 --verify-overrides --no-card --load-state build/port/states/main_menu.t2state --press 1500:DOWN:4 --press 1800:A:4"; HARD=$((S + 600)); FASTENV="TAK2_FUZZ=${n#menu_extras}:2400" ;;
      menu_dinky*) CMD="--seconds $S --frames 30000 --verify-overrides --no-card --load-state build/port/states/main_menu.t2state --press 1500:DOWN:4 --press 1650:DOWN:4 --press 1900:A:4"; HARD=$((S + 600)); FASTENV="TAK2_FUZZ=${n#menu_dinky}:2500" ;;
      menu_options*) CMD="--seconds $S --frames 30000 --verify-overrides --no-card --load-state build/port/states/main_menu.t2state --press 1500:DOWN:4 --press 1650:DOWN:4 --press 1800:RIGHT:4 --press 2000:A:4"; HARD=$((S + 600)); FASTENV="TAK2_FUZZ=${n#menu_options}:2600" ;;
      menu_fuzz*) CMD="--seconds $S --frames 30000 --verify-overrides --no-card --load-state build/port/states/main_menu.t2state"; HARD=$((S + 600)); FASTENV="TAK2_FUZZ=${n#menu_fuzz}:1450" ;;
      *) CMD="--seconds $S --frames 9000 --fast-clock --verify-overrides --load-state build/port/states/$n.t2state"; HARD=$((S + 600)); FASTENV="TAK2_FUZZ=${VERIFY_FUZZ_SEED:-3}:3320 TAK2_FAST_CLOCK=1" ;;
    esac
    env TAK2_CRASHBT=1 $FASTENV perl -e 'alarm shift; exec @ARGV' $HARD $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" $CMD > $OUT 2>&1; rc=$?
    grep -E "verification|result" $OUT
    [ $rc -eq 142 ] && echo "hard timeout ($HARD s) in $n: killed (no frame progress; see $OUT)"
    if grep -q "\*\*\* signal" $OUT; then
      bad=$(grep -o "\(host_fn_\|gm_invoke_fn_\)[0-9A-F]\{8\}" $OUT | head -1 | sed 's/.*fn_//')
      [ -z "$bad" ] && { echo "crash outside any host override ($n): see $OUT"; return 1; }
      echo "crash in host_fn_$bad ($n): disabled"; echo $bad >> runtime/overrides_disabled.txt; echo "- $bad: crashes (garbage pointer) when run as an enabled override in $n; found by verify_states2.sh" >> docs/port/bad_overrides.md
    elif [ $rc -ne 0 ] && [ $rc -ne 142 ] && ! grep -q "^result:" $OUT; then echo "run died without a result (rc $rc) in $n: see $OUT"; return 1
    else return 0; fi
  done
}
for n in "$@"; do
  echo "== $n"
  run_one $n
done
[ -n "$NO_MERGE" ] || { cp build/port/hybrid_verify.tsv build/port/hybrid_verify_states.tsv; python3 tools/port/merge_enabled.py; }
