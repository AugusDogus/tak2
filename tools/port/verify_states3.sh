#!/bin/sh
# verify_states3.sh [NAME...]: verify_states2.sh with a SIGKILL watchdog (the verifier handles SIGALRM itself, so perl's alarm never killed a
# hung run: vs9 sat on L_DRMTWR for 2 h) and per-run outputs: build/port/vsout/<tag>_<route>_<try>.{out,tsv,reach}
# (.reach = functions called in that run: the coverage map, tools/port/coverage_map.py). Routes: see route_cmd below; VS_ROUTES_EXTRA may add more.
cd "$(dirname "$0")/../.."
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
export TAK2_VERIFY_STATE=${TAK2_VERIFY_STATE:-build/port/verify_state.tsv} TAK2_VERIFY_ENABLED_OUT=${TAK2_VERIFY_ENABLED_OUT:-build/port/verify_enabled.txt} TAK2_VERIFY_NOLIVE=1
export TAK2_CALLEE_READS="${TAK2_CALLEE_READS:-$PWD/build/port/callee_reads.tsv}"   # argument registers each callee reads (tools/port/callee_reads.py): the verifier compares them at every callee call
export TAK2_RET_READS="${TAK2_RET_READS:-$PWD/build/port/ret_reads.tsv}"   # result-reading return sites (tools/port/ret_reads.py): void host versions whose result the caller reads fail
BIN="${TAK2_BIN:-build/port/rt/tak2_cycle}"
S=${VERIFY_STATE_SECS:-420}
TAG=${VS_TAG:-vs}
mkdir -p build/port/vsout
. tools/port/routes.sh
run_one() {
  n=$1; try=0
  while [ $try -lt 8 ]; do
    try=$((try + 1)); B=build/port/vsout/${TAG}_${n}_$try
    route_cmd "$n" || { echo "unknown route $n"; return 1; }
    while [ "$(sysctl -n vm.loadavg | awk "{print int(\$2)}")" -gt "$(( $(sysctl -n hw.ncpu) * ${TAK2_LOAD_FACTOR:-1} ))" ]; do sleep 30; done   # the user works on this Mac: wait while the load average is above the core count
    env TAK2_CRASHBT=1 TAK2_AUDIO_MUTE=1 TAK2_VERIFY_REPORT=$B.tsv TAK2_VERIFY_REACH=$B.reach TAK2_VERIFY_PROBE_ABORTS=$B.aborts $FASTENV $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" $CMD > $B.out 2>&1 &
    pid=$!
    ( sleep $HARD; kill -0 $pid 2>/dev/null && { tools/port/kill_tree.sh $pid; kill -9 $pid; echo "WATCHDOG: killed after $HARD s" >> $B.out; } ) &   # only the child this script started, and its children
    wd=$!
    wait $pid; rc=$?
    kill $wd 2>/dev/null
    grep -E "verification|result|WATCHDOG" $B.out
    if grep -q "\*\*\* signal" $B.out; then
      bad=$(grep -o "\(host_fn_\|gm_invoke_fn_\)[0-9A-F]\{8\}" $B.out | head -1 | sed 's/.*fn_//')
      [ -z "$bad" ] && { echo "crash outside any host override ($n): see $B.out"; return 1; }
      echo "crash in host_fn_$bad ($n): disabled"; echo $bad >> runtime/overrides_disabled.txt; echo "- $bad: crashes when run as an enabled override in $n; found by verify_states3.sh" >> docs/port/bad_overrides.md
    elif grep -q WATCHDOG $B.out; then echo "hung ($n): killed by the watchdog"; return 1
    elif ! grep -q "^result:" $B.out; then echo "run died without a result (rc $rc) in $n: see $B.out"; return 1
    else return 0; fi
  done
}
for n in "$@"; do
  echo "== $n"
  run_one $n
done
