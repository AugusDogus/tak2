#!/usr/bin/env python3
# portify_batch.py [--list FILE]: portify every unit in the list (default: the typed-memory rows of build/port/hybrid_scan.tsv), keep a rewrite only if the unit
# still scores EXACTLY the same against the matching build (score.py), otherwise restore the file. Results: build/port/portify_batch.tsv
import sys, os, re, subprocess, concurrent.futures as cf
R = os.getcwd(); sys.path.insert(0, R + '/tools/port')
import portify
lst = None
FIX2 = '--fix2' in sys.argv
if '--list' in sys.argv: lst = sys.argv[sys.argv.index('--list') + 1]
if lst: fns = [l.split()[0] for l in open(lst) if l.strip()]
elif FIX2: fns = sorted(f[:-4] for f in os.listdir(R + '/src/game') if f.endswith('.cpp'))
else: fns = [l.split('\t')[0] for l in open(R + '/build/port/hybrid_scan.tsv') if l.split('\t')[1] == 'typed-memory']
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math')

def score(fn):
    e = dict(env, OBJTAG='pf_' + fn)
    r = subprocess.run(['python3', R + '/tools/match/score.py', R + '/src/game/%s.cpp' % fn, fn, '-q'], capture_output=True, text=True, env=e)
    m = re.search(r'([0-9.]+)%', r.stdout + r.stderr)
    return (m.group(1) if m else None), (r.stdout + r.stderr).strip().splitlines()[-1:] 

def one(fn):
    p = R + '/src/game/%s.cpp' % fn
    orig = open(p).read()
    if 'port/types.h' in orig and not FIX2:   # includes the header but the scan still found plain members: run the struct rewrite on the text without the include
        stripped = re.sub(r'#include "port/types.h"\n', '', orig, count=1)
        new, why = portify.portify(stripped)
        if new is None: return fn, 'skipped', why
        if new == orig: return fn, 'already', ''
    elif 'port/types.h' in orig:
        if not FIX2 or not re.search(r'[A-Za-z_]\w*\s*\*\*', re.sub(r'//[^\n]*', '', orig)): return fn, 'already', ''
        new = portify.rewrite_ptrptr(orig)   # second pass over units portified earlier: T** -> GP(T)*
        if new == orig: return fn, 'already', ''
    elif FIX2: return fn, 'not portable-sourced', ''
    else:
        new, why = portify.portify(orig)
        if new is None: return fn, 'skipped', why
    b, _ = score(fn)
    if b is None: return fn, 'no-baseline', ''
    open(p, 'w').write(new)
    a, tail = score(fn)
    if a != b:
        open(p, 'w').write(orig)
        return fn, 'reverted', 'score %s -> %s' % (b, a)
    return fn, 'ok', 'score %s' % a

with cf.ThreadPoolExecutor(int(os.environ.get('SCAN_JOBS', '2'))) as ex: res = list(ex.map(one, fns))
with open(R + '/build/port/portify_batch.tsv', 'w') as f:
    for r in res: f.write('\t'.join(r) + '\n')
from collections import Counter
print(Counter(r[1] for r in res))
