#!/usr/bin/env python3
# level_reach.py [--levels L1,L2] [--secs 60] [--enabled LIST] [--bisect]: overrides ON vs OFF level by level. For each level state in build/port/states
# (L_*.t2state): record an input tape with overrides OFF (deterministic clock, TAK2_FUZZ input from the state on: stick + button taps), then replay
# it ON vs OFF with tools/port/ov_compare.py (position, level, picture, audio per frame) using the experimental list. Writes docs/port/level_reach.md
# (one row per level: frames, result, first divergence, the overrides that ran there / the culprit) and build/port/level_reach.json.
# One game process at a time; waits while the load average is above the core count.
import os, sys, re, json, subprocess, time, glob
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PY = sys.executable
def arg(n, d=None): return sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
BIN = os.path.abspath(arg('--bin', R + '/build/port/experimental/tak2'))
ENV_DIR = os.path.join(os.path.dirname(BIN), 'env') if os.path.isdir(os.path.join(os.path.dirname(BIN), 'env')) else R + '/build/port/env'
ENABLED = os.path.abspath(arg('--enabled', R + '/build/port/experimental/runtime/overrides_enabled.txt'))
SECS = int(arg('--secs', '60')); ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
OUT = R + '/build/port/level_reach'; os.makedirs(OUT, exist_ok=True)
levels = arg('--levels').split(',') if arg('--levels') else sorted(os.path.basename(p)[:-8] for p in glob.glob(R + '/build/port/states/L_*.t2state'))
def wait_load():
    while os.getloadavg()[0] > float(os.environ.get('TAK2_LOAD_FACTOR', '1')) * os.cpu_count(): time.sleep(30)   # TAK2_LOAD_FACTOR: 1 while the user works on the Mac, higher at night
OUTJ = os.environ.get('LR_OUT_JSON', R + '/build/port/level_reach.json'); OUTMD = os.environ.get('LR_OUT_MD', R + '/docs/port/level_reach.md')   # a candidate's run (e.g. the AOT build) keeps its own results
res = json.load(open(R + '/build/port/level_reach.json')) if os.path.exists(R + '/build/port/level_reach.json') else {}
for lv in levels:
    st = R + '/build/port/states/%s.t2state' % lv; d = OUT + '/' + lv; os.makedirs(d + '/card', exist_ok=True)
    wait_load()
    # 1. the state's frame, then a tape recorded OFF with fuzz input from it (deterministic clock)
    p = run_own([BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--load-state', st, '--frames', '1', '--card', '--card-dir', d + '/card', '--no-fmv'],
                       cwd=d, env=dict(os.environ, TAK2_AUDIO_MUTE='1'), capture_output=True, text=True, timeout=600)
    m = re.search(r'\[state\] loaded .*: frame (\d+)', p.stdout + p.stderr)
    if not m: res[lv] = dict(result='state did not load'); continue
    f0 = int(m.group(1)); f1 = f0 + SECS * 30
    tape = d + '/fuzz.t2rec'
    if not os.path.exists(tape):
        wait_load()
        run_own([BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--load-state', st, '--frames', str(f1), '--card', '--card-dir', d + '/card', '--no-fmv', '--record', tape],
                       cwd=d, env=dict(os.environ, TAK2_AUDIO_MUTE='1', TAK2_QUERY_CLOCK='1', TAK2_FUZZ='%d:%d' % (sum(map(ord, lv)), f0 + 10)), capture_output=True, text=True, timeout=3600)
    # 2. ON vs OFF on that tape
    cmd = [PY, R + '/tools/port/ov_compare.py', BIN, '--tape', tape, '--state', st, '--frames', str(f1), '--enabled', ENABLED, '--out', d + '/ovc'] + (['--bisect'] if '--bisect' in sys.argv else [])
    o = run_own(cmd, capture_output=True, text=True, timeout=14400).stdout
    open(d + '/ov_compare.txt', 'w').write(o)
    import shutil as _sh   # disk rule (2026-10-12): the per-run folders (frame dumps, cards, bisection steps) go once the result is read; report + baseline cache stay
    for _x in (os.listdir(d + '/ovc') if os.path.isdir(d + '/ovc') else []):
        if os.path.isdir(os.path.join(d + '/ovc', _x)): _sh.rmtree(os.path.join(d + '/ovc', _x), ignore_errors=True)
    first = re.search(r'^GATE FAIL\. FIRST DIVERGENCE: (.*)$', o, re.M); cul = re.search(r'^CULPRIT\(S\): (.*)$', o, re.M)
    vr = re.findall(r'^VOIDRET (fn_[0-9A-F]{8})', o, re.M); act = re.search(r'overrides active (\d+)', o)
    res[lv] = dict(f0=f0, frames=f1 - f0, result='PASS' if 'GATE PASS' in o else 'FAIL', first=first.group(1)[:300] if first else '', culprits=cul.group(1) if cul else '',
                   voidret=sorted(set(vr)), active=int(act.group(1)) if act else 0, when=time.strftime('%Y-%m-%d %H:%M'))
    mine = res[lv]   # several instances may run on disjoint level lists: merge with what is on disk right before writing
    res = json.load(open(OUTJ)) if os.path.exists(OUTJ) else (json.load(open(R + '/build/port/level_reach.json')) if os.path.exists(R + '/build/port/level_reach.json') else {})
    res[lv] = mine
    json.dump(res, open(OUTJ, 'w'), indent=1)
    print('%-12s %s %s %s' % (lv, res[lv]['result'], res[lv]['first'][:150], res[lv]['culprits']), flush=True)
    # report
    L = ['# Level reach with native overrides ON (tools/port/level_reach.py)', '',
         'Per level state: an input tape recorded with overrides OFF (deterministic clock, fuzzed stick and buttons from the state on), replayed with the',
         'experimental list ON and OFF; compared per frame (tools/port/ov_compare.py: position, level, picture, audio). PASS = identical.', '',
         '| level | from frame | frames | overrides on | result | first divergence | culprit(s) / void results read |', '|---|---|---|---|---|---|---|']
    for k in sorted(res):
        r = res[k]
        L.append('| %s | %s | %s | %s | %s | %s | %s |' % (k, r.get('f0', '-'), r.get('frames', '-'), r.get('active', '-'), r.get('result', '-'), r.get('first', '').replace('|', '/')[:160], (r.get('culprits', '') + ' ' + ' '.join(r.get('voidret', []))).strip()))
    open(OUTMD, 'w').write('\n'.join(L) + '\n')
