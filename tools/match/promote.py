#!/usr/bin/env python3
"""promote.py FN "note": a Deferred unit that now passes ppcrun becomes Equivalent again (Object(Equivalent), log status Equivalent)."""
import sys
fn, note = sys.argv[1], sys.argv[2]
s = open('configure.py').read()
old = 'Object(NonMatching, "game/%s.cpp")' % fn
assert old in s, 'not a NonMatching unit: ' + fn
open('configure.py', 'w').write(s.replace(old, 'Object(Equivalent, "game/%s.cpp")' % fn))
L = open('docs/address_order_log_c.tsv').read().split('\n')
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] == fn and len(f) > 2 and f[2] == 'Deferred':
        f[2] = 'Equivalent'; f[-1] += ' ; PROMOTED 2026-10-04: ' + note
        L[i] = '\t'.join(f)
open('docs/address_order_log_c.tsv', 'w').write('\n'.join(L))
print('promoted', fn)
