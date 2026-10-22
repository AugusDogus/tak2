#!/usr/bin/env python3
# ddmin.py : find a minimal set of overrides that breaks a run. usage: ddmin.py FRAMES [--enabled]
#   default: criterion = the verification run crashes. --enabled: criterion = a plain --overrides run (render mode, scripted route to the first level)
#   ends in the wrong place (< 2e9 emulated instructions at frame 5000; the reference run reaches the level and does 6e9).
import subprocess, re, os, sys, itertools
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from procutil import run_own
os.environ['TAK2_FAST_CLOCK'] = '1'   # routes are timed against the legacy clock
sys.path.insert(0, os.getcwd() + '/.venv/lib/python3.14/site-packages')
R = os.getcwd(); frames = sys.argv[1] if len(sys.argv) > 1 else '300'
ISO = os.environ.get('TAK2_ISO', R + '/orig/G2FE78/game.iso')
ENABLED = '--enabled' in sys.argv
addrs = sorted(set(re.findall(r'0x([0-9A-F]{8})', re.search(r'host_override_addrs\(\) \{ return \{(.*?)\}; \}', open(R + '/runtime/generated/overrides.cpp').read()).group(1))))
if ENABLED: addrs = [l.strip() for l in open(R + '/runtime/overrides_enabled.txt') if l.strip()]
ROUTE = os.environ.get("DD_ROUTE", "--press 650:DOWN:1 --press 690:A:3 --press 1200:START:3 --press 1290:DOWN:1 --press 1330:A:3 --press 1600:B:3 --press 1950:A:3 --press 2100:DOWN:1 --press 2140:A:3 --press 3800:SUP:300 --press 4200:SRIGHT:200").split()
def bad_enabled(s):
    e = dict(os.environ, TAK2_OVERRIDES_ONLY=' '.join(s))
    try: r = run_own([os.environ.get('TAK2_BIN', R + '/build/port/rt/tak2'), '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', R + '/build/port/env', '--iso', ISO, '--frames', os.environ.get('DD_FRAMES', '5000'), '--fast-clock', '--overrides'] + ROUTE + os.environ.get('DD_EXTRA', '').split(), capture_output=True, text=True, env=e, timeout=240)
    except subprocess.TimeoutExpired: return True   # run_own already killed the child's own process group (never kill by name)   # a hang counts as broken
    m = re.search(r'result: .*? steps (\d+)', r.stderr)
    if os.environ.get('DD_VISUAL'):   # criterion: the screenshot at frame DD_VISUAL has a dark lower half (black ground bug)
        shot = '/tmp/dd_visual.png'
        try: os.remove(shot)
        except OSError: pass
        e2 = dict(e); 
        try: r = run_own([os.environ.get('TAK2_BIN', R + '/build/port/rt/tak2'), '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', R + '/build/port/env', '--iso', ISO, '--frames', os.environ.get('DD_FRAMES', '3320'), '--overrides', '--screenshot', shot, '--shot-frames', os.environ['DD_VISUAL']] + ROUTE + os.environ.get('DD_EXTRA', '').split(), capture_output=True, text=True, env=e2, timeout=240)
        except subprocess.TimeoutExpired: return True   # run_own already killed the child's own process group (never kill by name)
        if not os.path.exists(shot): return True
        from PIL import Image
        im = Image.open(shot).convert('L'); w, h = im.size; lo = im.crop((0, int(h * 0.6), w, h)); px = list(lo.getdata()); mean = sum(px) / len(px)
        print('  visual mean %.1f (%d overrides)' % (mean, len(s)), flush=True)
        return mean < 12
    if os.environ.get('DD_HALT'): return 'HALT' in r.stderr or r.returncode != 0
    return r.returncode != 0 or not m or int(m.group(1)) < 2000000000
def bad(s):
    if ENABLED: return bad_enabled(s)
    e = dict(os.environ, TAK2_VERIFY_ONLY=' '.join(s))
    try: r = run_own([os.environ.get('TAK2_BIN', R + '/build/port/rt/tak2'), '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', R + '/build/port/env', '--iso', ISO, '--headless', '--frames', frames, '--verify-overrides'] + ROUTE, capture_output=True, text=True, env=e, timeout=int(os.environ.get('DD_TIMEOUT', '150')))
    except subprocess.TimeoutExpired:
        return True   # run_own already killed the child's own process group (never kill by name)   # a hang counts as the failure
    if os.environ.get('DD_HALT'): return 'HALT' in r.stderr or r.returncode != 0
    return r.returncode != 0
cur = addrs
if not bad(cur): print('full set does not crash'); sys.exit()
n = 2
while len(cur) >= 2:
    chunk = max(1, len(cur) // n); reduced = False
    for i in range(0, len(cur), chunk):
        cand = cur[:i] + cur[i + chunk:]
        if cand and bad(cand): cur = cand; n = max(n - 1, 2); reduced = True; break
    if not reduced:
        if chunk == 1: break
        n = min(len(cur), n * 2)
print('minimal crashing set:', ' '.join(cur))
