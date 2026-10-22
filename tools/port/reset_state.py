#!/usr/bin/env python3
# reset_state.py LIST [STATE]: reset the live-verification rows of the functions in LIST (fn_X or X per line) to 0 passes / 0 calls / not failed,
# so a function whose conversion changed is judged again from scratch (used after a converter fix). Prints how many rows changed.
import sys, os
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
state = sys.argv[2] if len(sys.argv) > 2 else R + '/build/port/verify_state.tsv'
want = set(l.strip().replace('fn_', '') for l in open(sys.argv[1]) if l.strip())
out = []; n = 0
for l in open(state):
    p = l.rstrip('\n').split('\t')
    if p and p[0] in want and (p[1] != '0' or p[2] != '0' or p[3] != '0'):
        p = [p[0], '0', '0', '0', '']; n += 1; l = '\t'.join(p) + '\n'
    out.append(l)
open(state, 'w').write(''.join(out)); print('%d rows reset' % n)
