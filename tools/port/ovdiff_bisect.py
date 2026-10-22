#!/usr/bin/env python3
# ovdiff_bisect.py LEVELSTATE SEED: find the override(s) that make a level's random-input run differ from the override-free run (see ovdiff.sh).
# Criterion: Tak's position samples (every 100 frames) differ from build/port/ovdiff/<name>_off.pos. Delta-debugging over runtime/overrides_enabled.txt.
import os, subprocess, sys, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from procutil import run_own
R = os.getcwd(); name = sys.argv[1]; seed = sys.argv[2] if len(sys.argv) > 2 else '1'
BIN = os.environ.get('TAK2_BIN', R + '/build/port/rt/tak2'); ISO = os.environ.get('TAK2_ISO', R + '/orig/G2FE78/game.iso')
ref = open('%s/build/port/ovdiff/%s_off.pos' % (R, name)).read().split('\n')
f0 = 3300 if name.startswith('L_') else 3700; f1 = f0 + 3000
addrs = [l.strip() for l in open(R + '/runtime/overrides_enabled.txt') if l.strip()]
def bad(s):
    e = dict(os.environ, TAK2_OVERRIDES_ONLY=' '.join(s), TAK2_FUZZ='%s:%d' % (seed, f0 + 20), TAK2_TAKPOS='100'); 
    if name.startswith('L_'): e['TAK2_FAST_CLOCK'] = '1'
    cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', R + '/build/port/env', '--iso', ISO, '--overrides', '--frames', str(f1 + 5), '--load-state', '%s/build/port/states/%s.t2state' % (R, name)] + (['--fast-clock'] if name.startswith('L_') else [])
    try: r = run_own(cmd, capture_output=True, text=True, env=e, timeout=300)
    except subprocess.TimeoutExpired: return True   # run_own already killed the child's own process group (never kill by name)
    pos = [' '.join(l.split()[1:2] + l.split()[5:8]) for l in r.stderr.split('\n') if 'takpos' in l]
    ours = [' '.join([l.split()[1], l.split()[5], l.split()[6], l.split()[7]]) for l in r.stderr.split('\n') if 'takpos' in l]
    # the reference file holds "fNNNN x y z" lines
    refl = [l for l in ref if l]
    oursl = [' '.join(l.split()[1:2] + l.split()[5:8]) for l in r.stderr.split('\n') if 'takpos' in l]
    oursl = ['%s %s %s %s' % (l.split()[1], l.split()[5], l.split()[6], l.split()[7]) for l in r.stderr.split('\n') if 'takpos' in l]
    return oursl != refl
print('full set differs:', bad(addrs), flush=True)
if not bad(addrs): print('nothing to do'); sys.exit(0)
# ddmin
n = 2; s = addrs
while len(s) >= 2:
    chunk = max(1, len(s) // n); subs = [s[i:i + chunk] for i in range(0, len(s), chunk)]; reduced = False
    for sub in subs:
        if bad(sub): s = sub; n = 2; reduced = True; print('->', len(s), flush=True); break
    if not reduced:
        for sub in subs:
            comp = [a for a in s if a not in sub]
            if comp and bad(comp): s = comp; n = max(n - 1, 2); reduced = True; print('->', len(s), flush=True); break
    if not reduced:
        if n >= len(s): break
        n = min(len(s), n * 2)
print('minimal differing set:', ' '.join(s))
