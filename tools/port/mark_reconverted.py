#!/usr/bin/env python3
# mark_reconverted.py LIST...: units whose conversion changed: their FAILED rows are reset (to be judged again) and their passing/partial rows go into
# build/port/stale.tsv (not counted as judged on the current build until a batch re-judges them).
import sys
ch = set()
for f in sys.argv[1:]: ch |= set(l.strip().replace('fn_', '') for l in open(f) if l.strip())
st = set(l.strip() for l in open('build/port/stale.tsv') if l.strip())
rows = [l.rstrip('\n').split('\t') for l in open('build/port/verify_state.tsv')]
out = []; nf = 0; ns = 0
for r in rows:
    if len(r) > 3 and r[0] in ch:
        if r[3] == '1': r = [r[0], '0', '0', '0', '']; nf += 1
        elif int(r[1]) > 0 and r[0] not in st: st.add(r[0]); ns += 1
    out.append('\t'.join(r) + '\n')
open('build/port/verify_state.tsv', 'w').write(''.join(out))
open('build/port/stale.tsv', 'w').write(''.join(a + '\n' for a in sorted(st)))
print('reset %d failed rows, %d rows marked stale (stale list now %d)' % (nf, ns, len(st)))
