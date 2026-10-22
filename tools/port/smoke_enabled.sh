#!/bin/sh
# smoke_enabled.sh [BASE_LIST]: boot + level smoke test of runtime/overrides_enabled.txt (700 frames, hang/crash = failure). On failure the entries that are
# not in BASE_LIST (default: the list at git HEAD) are bisected by prefix; each culprit is appended to runtime/overrides_disabled.txt and removed from the list.
# (A forwarder to a function that never returns passed live verification but hung the real run: fn_80273668.)
cd "$(dirname "$0")/../.."
BASE=${1:-/tmp/smoke_base.txt}
[ -n "$1" ] || git show HEAD:runtime/overrides_enabled.txt > "$BASE"
CUR=runtime/overrides_enabled.txt
ISO="${TAK2_ISO:-orig/G2FE78/game.iso}"
BIN="${TAK2_BIN:-build/port/rt/tak2}"
run() {   # run LIST: 0 = fine (boot route, then SMOKE_LEVELS warped to, each must reach its frame count without a HALT)
  cp "$1" "$CUR"
  TAK2_FAST_CLOCK=1 perl -e 'alarm 200; exec @ARGV' $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --fast-clock --frames 700 --press 650:DOWN:1 --press 690:A:3 >/tmp/smoke.out 2>&1
  grep -q "frames 700" /tmp/smoke.out || return 1
  perl -e 'alarm 300; exec @ARGV' $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --card --frames 900 --replay docs/port/tapes/session_run1.t2rec >/tmp/smoke_r.out 2>&1   # real clock + memory card + the recorded session
  grep -q "frames 900" /tmp/smoke_r.out || return 1
  B="--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3"
  for L in ${SMOKE_LEVELS-ST1D1 ST2RAA}; do
    TAK2_FAST_CLOCK=1 perl -e 'alarm 400; exec @ARGV' $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --fast-clock --frames 3500 --goto-level $L 2400 $B >/tmp/smoke_l.out 2>&1
    grep -q "frames 3500" /tmp/smoke_l.out || return 1
  done
  # the user tape must end exactly where the overrides-off run does (docs/port/record_howto.md): catches overrides that change gameplay without crashing
  TAK2_TAKPOS=24090 perl -e 'alarm 600; exec @ARGV' $BIN --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "$ISO" --overrides --card --frames 24100 --replay docs/port/tapes/session_run1.t2rec 2>&1 | grep -q "f24090 actor [0-9A-F]* pos -134.33 109.05 9.88" || return 1
  return 0
}
sort -u "$CUR" > /tmp/smoke_full.txt
sort -u "$BASE" > /tmp/smoke_b.txt
comm -23 /tmp/smoke_full.txt /tmp/smoke_b.txt > /tmp/smoke_new.txt
echo "smoke: $(wc -l < /tmp/smoke_full.txt) enabled, $(wc -l < /tmp/smoke_new.txt) new"
while :; do
  cat /tmp/smoke_b.txt /tmp/smoke_new.txt > /tmp/smoke_try.txt
  if run /tmp/smoke_try.txt; then echo "smoke ok: $(wc -l < /tmp/smoke_try.txt) entries"; sort -u /tmp/smoke_try.txt > "$CUR"; exit 0; fi
  n=$(wc -l < /tmp/smoke_new.txt)
  if [ "$n" -eq 0 ]; then echo "smoke FAILED with the base list alone"; cp /tmp/smoke_full.txt "$CUR"; exit 1; fi
  lo=0; hi=$n   # smallest prefix length that fails
  while [ $((hi - lo)) -gt 1 ]; do
    mid=$(((lo + hi) / 2))
    (cat /tmp/smoke_b.txt; head -n $mid /tmp/smoke_new.txt) > /tmp/smoke_try.txt
    if run /tmp/smoke_try.txt; then lo=$mid; else hi=$mid; fi
  done
  bad=$(sed -n "${hi}p" /tmp/smoke_new.txt)
  echo "smoke culprit: $bad"; echo "$bad" >> runtime/overrides_disabled.txt; echo "- $bad: passed live verification but hangs/crashes the boot run (smoke_enabled.sh)" >> docs/port/bad_overrides.md
  grep -v "^$bad\$" /tmp/smoke_new.txt > /tmp/smoke_new2.txt; mv /tmp/smoke_new2.txt /tmp/smoke_new.txt
done
