#!/usr/bin/env python3
# merge_states.py OUT_STATE STATE...: add up verify state files (addr passes calls bad why) from parallel verify runs; writes build/port/verify_enabled.txt (passes >= 2, not bad)
# and build/port/hybrid_verify.tsv (the format bad_report.py / native_gap.py read).
import sys, collections
import os
out = sys.argv[1]; need = int(os.environ.get("TAK2_VERIFY_NEED", "12"))   # the verifier's own threshold (main_aurora.cpp: 12 matching calls)
acc = {}
for f in sys.argv[2:]:
    try: lines = open(f).read().split('\n')
    except OSError: continue
    for l in lines:
        p = l.split('\t')
        if len(p) < 4: continue
        a = p[0]; ps, cs, bd = int(p[1]), int(p[2]), int(p[3]); why = p[4] if len(p) > 4 else ''
        r = acc.setdefault(a, [0, 0, 0, ''])
        r[0] += ps; r[1] += cs; r[2] |= bd
        if bd and not r[3]: r[3] = why
with open(out, 'w') as f:
    for a, r in sorted(acc.items()): f.write('%s\t%d\t%d\t%d\t%s\n' % (a, r[0], r[1], r[2], r[3]))
en = [a for a, r in sorted(acc.items()) if r[0] >= need and not r[2]]
open('build/port/verify_enabled.txt', 'w').write(''.join(a + '\n' for a in en))
with open('build/port/hybrid_verify.tsv', 'w') as f:
    for a, r in sorted(acc.items()):
        k = 'FAILED' if r[2] else 'enabled' if r[0] >= need else 'partial' if r[1] else 'never-called'
        f.write('%s\t%s\t%d calls\t%d passes\t%s\n' % (a, k, r[1], r[0], r[3]))
c = collections.Counter(('FAILED' if r[2] else 'enabled' if r[0] >= need else 'partial' if r[1] else 'never-called') for r in acc.values())
print('merged %d state files: %s' % (len(sys.argv) - 2, dict(c)))
