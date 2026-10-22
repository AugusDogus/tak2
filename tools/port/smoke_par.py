#!/usr/bin/env python3
# smoke_par.py: parallel smoke test + culprit search for newly enabled overrides. The enabled list (runtime/overrides_enabled.txt) must hold base + new; every test restricts the
# run to a subset with TAK2_OVERRIDES_ONLY. A test = boot 700 frames, tape replay 900 frames, two level warps, and the full tape ending at the overrides-off position.
# Search: split the new entries into chunks, test base+chunk in parallel, recurse into failing chunks; singletons that fail are disabled (overrides_disabled.txt, bad_overrides.md).
import os, re, subprocess, sys, concurrent.futures as cf, threading
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
R = os.getcwd(); BIN = os.environ.get('TAK2_BIN', R + '/build/port/rt/tak2_cycle'); ISO = os.environ.get('TAK2_ISO', R + '/orig/G2FE78/game.iso')
JOBS = int(os.environ.get('SMOKE_JOBS', '4')); LEVELS = os.environ.get('SMOKE_LEVELS', 'ST1D1 ST2RAA').split()
BASE = [l.strip() for l in subprocess.check_output(['git', 'show', 'HEAD:runtime/overrides_enabled.txt'], cwd=R).decode().split('\n') if l.strip()]
CAND = os.environ.get('SMOKE_CANDIDATES', R + '/build/port/enabled_candidates.txt')   # base + new passes (cyc8 writes it); runtime/overrides_enabled.txt stays the committed good list
CUR = [l.strip() for l in open(CAND) if l.strip()]
os.environ['TAK2_ENABLED_LIST'] = CAND
dis = {l.strip() for l in open(R + '/runtime/overrides_disabled.txt') if l.strip() and l[0] != '#'}
base = sorted(set(BASE) - dis); new = sorted(set(CUR) - set(BASE) - dis)
assert not (set(BASE) & dis), 'the committed enabled list contains disabled entries: %s' % sorted(set(BASE) & dis)
B = ['--press', '650:DOWN:1', '--press', '690:A:3', '--press', '1200:START:3', '--press', '1290:DOWN:1', '--press', '1330:A:3', '--press', '1600:B:3', '--press', '1950:A:3', '--press', '2100:DOWN:1', '--press', '2140:A:3']
common = ['--dol', 'orig/G2FE78/sys/main.dol', '--env', 'build/port/env', '--iso', ISO, '--overrides']
lock = threading.Lock(); tests = [0]
sem = threading.BoundedSemaphore(JOBS)   # at most JOBS game processes at any time (nested searches share it)
def run(args, env_extra, limit, ok):
    e = dict(os.environ, **env_extra)
    try: r = run_own([BIN] + common + args, cwd=R, env=e, capture_output=True, text=True, timeout=limit)
    except subprocess.TimeoutExpired: return False
    return ok in (r.stdout + r.stderr)
def run_out(args, env_extra, limit):
    e = dict(os.environ, **env_extra)
    try: r = run_own([BIN] + common + args, cwd=R, env=e, capture_output=True, text=True, timeout=limit)
    except subprocess.TimeoutExpired: return ''
    return r.stdout + r.stderr
def test(addrs):
    with sem: return _test(addrs)
def _test(addrs):
    only = ' '.join(addrs)
    with lock: tests[0] += 1
    env = {'TAK2_OVERRIDES_ONLY': only}
    if not run(['--fast-clock', '--frames', '700', '--press', '650:DOWN:1', '--press', '690:A:3'], dict(env, TAK2_FAST_CLOCK='1'), 300, 'frames 700'): return False
    # the player's boot path: real clock (no --fast-clock), human-paced presses (held 4 frames) at the memory-card prompt, card on and card off (halt at 801BA0F0 in the first real session)
    P = ['--press', '1000:DOWN:4', '--press', '1100:A:4', '--press', '1300:START:4', '--press', '1900:A:4', '--press', '2500:DOWN:4', '--press', '2560:A:4', '--press', '3200:A:4', '--press', '3600:A:4']
    for card in (['--card'], ['--no-card']):
        fm = '/tmp/smoke_fm_%d_%d.txt' % (os.getpid(), threading.get_ident()); open(fm, 'w').close()
        out = run_out(['--frames', '3800'] + card + P, dict(env, TAK2_FRAMEMEAN=fm), 600)
        if 'frames 3800' not in out: return False
        m = re.search(r'DSP command lists processed (\d+) \(ticks (\d+)\)', out)
        if m and int(m.group(2)) > 100 and int(m.group(1)) < 0.98 * int(m.group(2)): return False   # AX must run at the AI tick rate (the 60 % bug)
        if run_own([sys.executable, R + '/tools/port/flashcheck.py', fm], capture_output=True).returncode != 0: return False   # no single-frame magenta flashes
    if not run(['--card', '--frames', '900', '--replay', 'docs/port/tapes/session_run1.t2rec'], env, 300, 'frames 900'): return False
    for L in LEVELS:
        if not run(['--fast-clock', '--frames', '3500', '--goto-level', L, '2400'] + B, dict(env, TAK2_FAST_CLOCK='1'), 600, 'frames 3500'): return False
    return tape_ok(env)
def tape_ok(env):
    r = run_own([BIN] + common + ['--card', '--frames', '24100', '--replay', 'docs/port/tapes/session_run1.t2rec'], cwd=R, env=dict(os.environ, **env, TAK2_TAKPOS='24090'), capture_output=True, text=True, timeout=900)
    return 'pos -236.10 60.54 10.77' in (r.stdout + r.stderr)
good = []; culprits = []
open(R + '/build/port/smoke_culprits.txt', 'w').close()
def search(chunk, ex):
    # returns after classifying every entry of chunk
    if not chunk: return
    if test(base + chunk):   # independent of the other chunks: an interaction between entries must not make every later test fail
        with lock: good.extend(chunk)
        print('ok chunk of %d (total good %d)' % (len(chunk), len(good)), flush=True); return
    if len(chunk) == 1:
        with lock: culprits.append(chunk[0])
        print('culprit', chunk[0], flush=True)
        with open(R + '/build/port/smoke_culprits.txt', 'a') as f: f.write(chunk[0] + '\n')   # applied to overrides_disabled.txt / bad_overrides.md at the end (keeps the working tree clean for merges)
        return
    k = min(JOBS, len(chunk)); parts = [chunk[i::k] for i in range(k)] if len(chunk) > 8 else [chunk[:len(chunk) // 2], chunk[len(chunk) // 2:]]
    print('split %d -> %s' % (len(chunk), [len(p) for p in parts]), flush=True)
    with cf.ThreadPoolExecutor(min(JOBS, len(parts))) as pool: list(pool.map(lambda p: search(p, ex), parts))
if not test(base): print('base list fails the smoke test'); sys.exit(1)
print('base ok (%d); %d new entries' % (len(base), len(new)), flush=True)
search(new, None)
final = sorted(set(base) | set(good))
# the union can still fail through interactions between entries: drop halves of the new entries until it passes, then add back what the halves tested fine one by one is too slow; keep the passing prefix
gl = sorted(good)
while gl and not test(sorted(set(base) | set(gl))):
    print('combination of %d new entries fails; halving' % len(gl), flush=True)
    lo, hi = 0, len(gl)   # largest prefix that passes (monotone assumption), then retry the rest in smaller pieces
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if test(sorted(set(base) | set(gl[:mid]))): lo = mid
        else: hi = mid
    bad = gl[hi - 1]; print('interaction culprit', bad, flush=True); culprits.append(bad); gl.remove(bad)
final = sorted(set(base) | set(gl)); good = gl
open(R + '/runtime/overrides_enabled.txt', 'w').write(''.join(a + '\n' for a in final))
with open(R + '/runtime/overrides_disabled.txt', 'a') as f: f.write(''.join(a + '\n' for a in culprits))
with open(R + '/docs/port/bad_overrides.md', 'a') as f: f.write(''.join('- %s: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification\n' % a for a in culprits))
print('smoke_par: %d enabled (%d new kept, %d culprits, %d tests)' % (len(final), len(good), len(culprits), tests[0]))
