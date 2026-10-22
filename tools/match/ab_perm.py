# usage: ab_perm.py FILE FN L1-L2 [L3-L4 ...]  -> try every ordering of the (single-line) statements
# in each given line range (jointly across ranges, max 8! variants) and report the best score.
# With -w the best variant is written back to FILE. Needs PRODG_FLAGS and cwd = repo root.
import itertools, subprocess, sys, os, re
args = [a for a in sys.argv[1:] if a != '-w']
write = '-w' in sys.argv
path, fn = args[0], args[1]
ranges = [tuple(int(x) for x in r.split('-')) for r in args[2:]]
lines = open(path).read().split('\n')
def score(txt):
    tmp = os.path.join(os.path.dirname(path), '_perm.cpp')
    open(tmp, 'w').write(txt)
    out = subprocess.run(['python3', 'tools/match/score.py', tmp, fn, '-q'], capture_output=True, text=True, env=dict(os.environ, PRODG_FLAGS='-O2 -ffast-math')).stdout
    m = re.search(r'([\d.]+)%', out)
    return float(m.group(1)) if m else -1
blocks = [lines[a - 1:b] for a, b in ranges]
best = (-1, None)
choices = [list(itertools.permutations(range(len(b)))) for b in blocks]
for combo in itertools.product(*choices):
    new = list(lines)
    for (a, b), blk, perm in zip(ranges, blocks, combo):
        new[a - 1:b] = [blk[i] for i in perm]
    sc = score('\n'.join(new))
    if sc > best[0]: best = (sc, '\n'.join(new), combo)
    if sc == 100.0: break
print(best[0], best[2])
if write and best[1]: open(path, 'w').write(best[1])
