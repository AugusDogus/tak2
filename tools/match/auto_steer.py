#!/usr/bin/env python3
"""auto_steer.py FN... : greedily add `// ppcdiff-run:` lines (generic input steering) to src/game/FN.cpp until the union
instruction coverage of ppcdiff reaches 90% of the original function (or no candidate helps). A candidate that shows a
real difference is NOT added (it is reported: the unit needs a fix). Prints one line per unit."""
import sys, os, re, subprocess, tempfile, concurrent.futures as cf
GEN = [
    'PPC_CMPVALS=1', 'PPC_SEEDSTUB=1', 'PPC_FEWVALS=2', 'PPC_FEWVALS=3 PPC_SEEDSTUB=1', 'PPC_CMPVALS=1 PPC_SEEDSTUB=1',
    'PPC_RANDDATA=1 PPC_SEEDSTUB=1', 'PPC_FEWVALS=2 PPC_CMPVALS=1', 'PPC_VRET=0', 'PPC_VRET=1', 'PPC_VRET=2', 'PPC_VRET=3',
]
ARGV = ['PPC_ARGS=a%d=%d' % (k, v) for k in range(1, 7) for v in (0, 1, 2)]
def cov_of(fn, src, extra, trials='10', sane=False):
    cf_ = tempfile.mktemp()
    open(cf_, 'w').close()
    env = dict(os.environ, PPCCOVFILE=cf_, LOOPSAFE='1', PPCMAXSTEPS='40000', PRODG_FLAGS='-O2 -ffast-math', OBJTAG='as_' + fn)
    for kv in extra.split():
        k, _, v = kv.partition('='); env[k] = v
    p = subprocess.run(['python3', 'tools/match/ppcdiff.py', fn, src, '--trials', trials] + (['--sane'] if sane else []), capture_output=True, text=True, env=env)
    o = p.stdout + p.stderr
    m = re.search(r'(\d+) identical, (\d+) different, (\d+) skipped', o); t = re.search(r'orig (\d+)/(\d+) inst', o)
    u = set()
    for l in open(cf_): u |= set(map(int, l.split()))
    os.remove(cf_)
    if not m: return None
    return u, int(m.group(1)), int(m.group(2)), int(m.group(3)), int(t.group(2)) if t else 0
def steer(fn):
    src = 'src/game/%s.cpp' % fn
    text = open(src).read()
    declared = [m.group(1).strip() for m in re.finditer(r'^//\s*ppcdiff-run:\s*(.*)$', text, re.M)]
    runs = [''] + declared
    u = set(); total = 0; bad = []
    for r in runs:
        res = cov_of(fn, src, r)
        if res: u |= res[0]; total = res[4] or total
    added = []
    if not total: return '%s NORESULT' % fn
    for cand in GEN + ARGV:
        if len(u) * 100 >= 90 * total and cand in ARGV: break
        if len(u) * 100 >= 90 * total: break
        res = cov_of(fn, src, cand)
        if not res: continue
        v, i, d, s, t = res
        if d: bad.append(cand); continue
        if len(v - u) > 0 and i > 0:
            u |= v; added.append(cand)
    if added:
        open(src, 'w').write(''.join('// ppcdiff-run: %s\n' % a for a in added) + text)
    return '%s cov=%d/%d (%d%%) added=%d bad=%s' % (fn, len(u), total, 100 * len(u) // max(total, 1), len(added), ','.join(bad))
if __name__ == '__main__':
    fns = sys.argv[1:]
    with cf.ThreadPoolExecutor(int(os.environ.get('AS_JOBS', '8'))) as ex:
        for r in ex.map(steer, fns): print(r, flush=True)
