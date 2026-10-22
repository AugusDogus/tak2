# permstores.py SRC FN FIRST LAST [OUT]: greedy statement-order search. The lines FIRST..LAST
# (1-based, inclusive) of SRC are one statement each; every variant that moves one statement to
# another position is scored (8 in parallel, each with its own OBJTAG), the best is kept, and the
# search repeats until 100% or no improvement. Writes the best source to OUT (default SRC.best).
# It optimises the score only: give it a block of INDEPENDENT statements (stores to distinct
# fields), or check the result for reordered dependencies (it once moved `p += n` above the
# stores that used p).
import sys, os, re, subprocess, itertools
from concurrent.futures import ThreadPoolExecutor
src, fn, first, last = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
out = sys.argv[5] if len(sys.argv) > 5 else src + '.best'
L = open(src).read().split('\n')
head, block, tail = L[:first - 1], L[first - 1:last], L[last:]
tmp = 'build/match/permstores'
os.makedirs(tmp, exist_ok=True)
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math')
def score(order, tag):
    p = '%s/%s_%s.cpp' % (tmp, fn, tag)
    open(p, 'w').write('\n'.join(head + [block[i] for i in order] + tail))
    e = dict(env, OBJTAG='ps%s' % tag)
    o = subprocess.run(['python3', 'tools/match/score.py', p, fn, '-q'], capture_output=True, text=True, env=e).stdout
    m = re.search(r'([\d.]+)%', o)
    return float(m.group(1)) if m else -1.0
best = list(range(len(block)))
bs = score(best, 'base')
print('start %.1f%%' % bs)
while bs < 100.0:
    cands = []
    n = len(best)
    for i in range(n):
        for j in range(n):
            if i == j: continue
            o = best[:]; x = o.pop(i); o.insert(j, x)
            if o not in cands: cands.append(o)
    with ThreadPoolExecutor(8) as ex:
        res = list(ex.map(lambda a: (score(a[1], str(a[0])), a[1]), enumerate(cands)))
    s, o = max(res, key=lambda r: r[0])
    if s <= bs: break
    bs, best = s, o
    print('-> %.1f%%' % bs)
open(out, 'w').write('\n'.join(head + [block[i] for i in best] + tail))
print('best %.1f%% written to %s' % (bs, out))
