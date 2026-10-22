#!/bin/sh
# cyc6.sh: verify (watchdog-protected) -> merge into the enabled list (old list + new passes - failures) -> smoke test -> bad_report -> ovdiff -> regress
cd "$(dirname "$0")/../.."
export PATH="$PWD/.venv/bin:$PATH" TAK2_BIN=build/port/rt/tak2_cycle
export VERIFY_BOOT_SECS=${VERIFY_BOOT_SECS:-2400} VERIFY_LEVEL_SECS=${VERIFY_LEVEL_SECS:-480}
git show HEAD:runtime/overrides_enabled.txt | sort -u > build/port/enabled_old.txt
tools/port/verify_all.sh reset > build/port/verify_all.out 2>&1
cp build/port/hybrid_verify.tsv build/port/hybrid_verify_final.tsv
python3 - <<'P'
old = {l.strip() for l in open('build/port/enabled_old.txt') if l.strip()}
new = {l.strip() for l in open('build/port/verify_enabled.txt') if l.strip()}
bad = {l.split('\t')[0] for l in open('build/port/hybrid_verify_final.tsv') if l.split('\t')[1] == 'FAILED'}
dis = {l.strip() for l in open('runtime/overrides_disabled.txt') if l.strip() and l[0] != '#'}
out = sorted((old | new) - bad - dis)
open('runtime/overrides_enabled.txt', 'w').write(''.join(a + '\n' for a in out))
print('merged enabled list: old %d, new passes %d, failed %d -> %d' % (len(old), len(new), len(bad), len(out)))
P
tools/port/smoke_enabled.sh
wc -l runtime/overrides_enabled.txt
python3 tools/port/bad_report.py | tail -1
tools/port/ovdiff.sh 2 > build/port/ovdiff2.txt 2>&1; cat build/port/ovdiff2.txt
tools/port/regress.sh | tail -1
echo CYC6-DONE
