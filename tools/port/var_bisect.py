#!/usr/bin/env python3
# var_bisect.py TAPE FRAME ADDR BADVALUE CANDIDATES [--state S]: ddmin over overrides (TAK2_OVERRIDES_ONLY) for "the 32-bit guest word at ADDR equals
# BADVALUE at FRAME" in a deterministic replay (TAK2_QUERY_CLOCK). FRAME must be a multiple of 6. Children run in their own process group
# (procutil.run_own); nothing is killed by name. Prints the minimal set.
import os, sys, struct, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from procutil import run_own
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TAPE, FRAME, ADDR, BAD = os.path.abspath(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3], 16), int(sys.argv[4], 0)
cands = [l.strip() for l in open(sys.argv[5]) if l.strip()]
STATE = sys.argv[sys.argv.index('--state') + 1] if '--state' in sys.argv else None
BIN = os.environ.get('TAK2_BIN', R + '/build/port/rt/tak2_cycle28'); ISO = os.path.join(R, 'orig/G2FE78/game.iso')
OUT = R + '/build/port/var_bisect'; os.makedirs(OUT, exist_ok=True); n = [0]
def bad(s):
    n[0] += 1; d = '%s/r%d' % (OUT, n[0]); os.makedirs(d + '/card', exist_ok=True); os.makedirs(d + '/runtime', exist_ok=True)
    open(d + '/runtime/overrides_enabled.txt', 'w').write(''.join(x + '\n' for x in s)); open(d + '/runtime/overrides_disabled.txt', 'w').write('')
    while os.getloadavg()[0] > float(os.environ.get('TAK2_LOAD_FACTOR', '1')) * os.cpu_count(): time.sleep(30)
    cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', R + '/build/port/env', '--iso', ISO, '--replay', TAPE, '--no-fmv', '--frames', str(FRAME + 2),
           '--hash-every', '6', '--hash-from', str(FRAME), '--card', '--card-dir', d + '/card', '--overrides'] + (['--load-state', STATE] if STATE else [])
    env = dict(os.environ, TAK2_OVERRIDES_ONLY=' '.join(s), TAK2_QUERY_CLOCK='1', TAK2_AUDIO_MUTE='1', TAK2_RAMDUMP='%d:%s/ram.bin' % (FRAME, d))
    try: run_own(cmd, cwd=d, env=env, capture_output=True, text=True, timeout=3600)
    except Exception: return False
    try:
        with open(d + '/ram.bin', 'rb') as f: f.seek(ADDR - 0x7E000000); v = struct.unpack('>I', f.read(4))[0]
        os.remove(d + '/ram.bin')
    except OSError: return False
    print('  %d candidates -> %d%s' % (len(s), v, '  BAD' if v == BAD else ''), flush=True); return v == BAD
if not bad(cands): print('the candidate set alone does not reproduce'); sys.exit(1)
c = list(cands); k = 2
while len(c) >= 2:
    ch = [c[i * len(c) // k:(i + 1) * len(c) // k] for i in range(k)]; red = False
    for x in ch:
        if bad(x): c = x; k = 2; red = True; break
    if not red:
        for x in ch:
            rest = [y for y in c if y not in x]
            if bad(rest): c = rest; k = max(k - 1, 2); red = True; break
    if not red:
        if k >= len(c): break
        k = min(len(c), 2 * k)
print('CULPRIT(S): ' + ' '.join(c))
