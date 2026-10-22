#!/usr/bin/env python3
"""downgrade.py FN "reason": an Equivalent unit that does not pass the canonical ppcdiff becomes Deferred:
configure.py links it as NonMatching (compiled and scored, never linked, even with --non-matching), the log row says Deferred."""
import sys, re
fn, reason = sys.argv[1], sys.argv[2]
p = 'configure.py'; s = open(p).read()
old = 'Object(Equivalent, "game/%s.cpp")' % fn
assert old in s, 'unit not registered as Equivalent: ' + fn
open(p, 'w').write(s.replace(old, 'Object(NonMatching, "game/%s.cpp")' % fn))
L = open('docs/address_order_log_c.tsv').read().split('\n')
for i, l in enumerate(L):
    f = l.split('\t')
    if f[0] == fn and len(f) > 2 and f[2] == 'Equivalent':
        f[2] = 'Deferred'; f[-1] += ' ; DEFERRED 2026-10-04: ' + reason
        L[i] = '\t'.join(f)
open('docs/address_order_log_c.tsv', 'w').write('\n'.join(L))
print('downgraded', fn)
