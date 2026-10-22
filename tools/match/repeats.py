#!/usr/bin/env python3
"""usage: repeats.py DUMP [MINLEN] [--exact]  -> maximal repeated instruction runs in an asm dump (rd.sh output / fn.py output).
Lines are normalised (registers, numbers, labels masked; --exact keeps numbers) so inlined helpers show up as repeats. Output: one line per
repeat family: length, occurrences (first line of each, 1-based file lines). Overlapping/sub-repeats of a longer family are dropped."""
import re, sys, collections
a = [x for x in sys.argv[1:] if not x.startswith('--')]
exact = '--exact' in sys.argv
path = a[0]; K = int(a[1]) if len(a) > 1 else 30
lines = []
for n, l in enumerate(open(path), 1):
    l = l.rstrip('\n').strip()
    if not l or l.startswith('##'): continue
    lines.append((n, l))
def norm(l):
    if re.match(r'\.L_\w+:', l): return None
    l = re.sub(r'\.L_\w+', 'L', l)
    l = re.sub(r'\bf\d+\b', 'f', l); l = re.sub(r'\br\d+\b', 'r', l)
    l = re.sub(r'lbl_\w+|fn_\w+', 'S', l)
    if not exact: l = re.sub(r'-?0x[0-9a-fA-F]+|-?\b\d+\b', 'N', l)
    return l
ins = [(n, norm(l)) for n, l in lines]
ins = [(n, t) for n, t in ins if t is not None]
toks = [t for _, t in ins]; pos = [n for n, _ in ins]
W = 12
h = collections.defaultdict(list)
for i in range(len(toks) - W):
    h[tuple(toks[i:i + W])].append(i)
seen = set(); fams = []
for i in range(len(toks) - W):
    if i in seen: continue
    cands = [j for j in h[tuple(toks[i:i + W])] if j > i]
    for j in cands:
        k = W
        while j + k < len(toks) and i + k < j and toks[i + k] == toks[j + k]: k += 1
        if k >= K:
            fams.append((k, i, j))
# group by (length, signature of first W tokens)
fam = collections.defaultdict(set)
for k, i, j in fams:
    key = (k, tuple(toks[i:i + 6]))
    fam[key].add(i); fam[key].add(j)
out = sorted(((k, sorted(v)) for (k, _), v in fam.items()), key=lambda x: -x[0])
covered = []
for k, v in out:
    v = [x for x in v if not any(s <= x < s + kk for s, kk in covered)]
    if len(v) < 2: continue
    for x in v: covered.append((x, k))
    print('len %d x%d: ' % (k, len(v)) + ' '.join(str(pos[x]) for x in v))
