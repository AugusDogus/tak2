#!/usr/bin/env python3
"""lighting_shots.py BINDIR [OUT]: before/after screenshots of the enhanced per-pixel lighting (--lighting pixel) against the original per-vertex lighting,
offscreen and muted, same frames in both runs (deterministic), at most 2 games at a time. Per spot: original/perpixel PNGs, a side-by-side, and
checks: black (luma < 6) and blown-out (luma > 250) pixel shares vs the original, mean change, and flicker (tools/port/flicker.py on every frame).
Writes OUT/report.md (default build/port/lighting_shots)."""
import os, sys, subprocess, re, json, concurrent.futures as cf
import numpy as np
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BIN = os.path.abspath(sys.argv[1]); OUT = os.path.abspath(sys.argv[2]) if len(sys.argv) > 2 else R + '/build/port/lighting_shots'
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
FF = R + '/build/port/stable/ffmpeg'
ST = R + '/build/port/states/'
DREAM = ['--press', '1000:DOWN:4', '--press', '1100:A:4', '--press', '1300:START:4', '--press', '1900:A:4', '--press', '2500:DOWN:4', '--press', '2560:A:4']
SPOTS = [   # name, label, start args, shot frames, last frame
    ('village', 'Pupununu Village (PLNTRM1A)', ['--load-state', ST + 'L_PLNTRM1A.t2state'], [3420, 3540], 3560),
    ('dream_world', 'Dream World 1-1 (ST1D1)', ['--load-state', ST + 'L_ST1D1.t2state'], [3420, 3540], 3560),
    ('dark_nightmare', 'Nightmare stage (ST1N2), dark area', ['--load-state', ST + 'L_ST1N2.t2state'], [3420, 3540], 3560),
    ('interior', 'Moonjuju Interior (ST2MJINT)', ['--load-state', ST + 'L_ST2MJINT.t2state'], [3420, 3540], 3560),
    ('many_lights', 'Dream Fortress (DRMFORT)', ['--load-state', ST + 'L_DRMFORT.t2state'], [3420, 3540], 3560),
    ('cutscene', 'Opening cutscene (Hello.cut, from boot)', DREAM, [2700, 2800], 2820),
]
MODES = [m.split('=', 1) for m in os.environ.get('LS_MODES', 'original=|perpixel=--lighting pixel').split('|')]   # name=extra args; the first is the 'before'
M0, M1 = MODES[0][0], MODES[1][0]
os.makedirs(OUT, exist_ok=True)
def run(spot, mode):
    name, label, start, shots, last = spot
    d = '%s/run/%s_%s' % (OUT, name, mode); os.makedirs(d + '/card', exist_ok=True)
    cmd = [BIN + '/tak2', '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', BIN + '/env', '--iso', ISO, '--overrides', '--no-fmv', '--card', '--card-dir', d + '/card',
           '--frames', str(last), '--screenshot', '%s/%s_%s_f%%d.png' % (OUT, name, mode), '--shot-frames', ','.join(map(str, shots))] + start + dict(MODES)[mode].split()
    env = dict(os.environ, TAK2_AUDIO_MUTE='1', TAK2_FRAMEMEAN=d + '/frames.txt', TAK2_ENABLED_LIST=BIN + '/runtime/overrides_enabled.txt')
    p = subprocess.run(['perl', '-e', 'alarm 900; exec @ARGV'] + cmd, cwd=BIN, env=env, capture_output=True, text=True)
    open(d + '/log.txt', 'w').write(p.stdout + p.stderr)
    fl = subprocess.run([sys.executable, R + '/tools/port/flicker.py', d + '/frames.txt'], capture_output=True, text=True).stdout.strip()
    m = re.search(r'(\d+) flicker events', fl)
    return int(m.group(1)) if m else -1, (re.findall(r'^result: .*', p.stdout + p.stderr, re.M) or ['no result'])[-1]
def img(p):
    r = subprocess.run([FF, '-v', 'error', '-i', p, '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True)
    import struct; w, h = struct.unpack('>II', open(p, 'rb').read(24)[16:24])   # PNG header (4:3 or 16:9 shots)
    return np.frombuffer(r.stdout, np.uint8).reshape(h, w, 3).astype(np.float64)
jobs = {}
if os.environ.get('LS_ANALYSE_ONLY'):
    res = {(s[0], m): (-1, 'not rerun') for s in SPOTS for m in (M0, M1)}
    for k in res:
        fl = subprocess.run([sys.executable, R + '/tools/port/flicker.py', '%s/run/%s_%s/frames.txt' % (OUT, k[0], k[1])], capture_output=True, text=True).stdout
        mm = re.search(r'(\d+) flicker events', fl); lg = open('%s/run/%s_%s/log.txt' % (OUT, k[0], k[1])).read()
        res[k] = (int(mm.group(1)) if mm else -1, (re.findall(r'^result: .*', lg, re.M) or ['no result'])[-1])
else:
    with cf.ThreadPoolExecutor(2) as ex:
        for s in SPOTS:
            for mode in (M0, M1): jobs[(s[0], mode)] = ex.submit(run, s, mode)
        res = {k: v.result() for k, v in jobs.items()}
L = ['# Before / after: %s vs %s' % (M0, M1), '', 'Binary %s. %s = `%s`; %s = `%s`. Offscreen, internal resolution = the offscreen window, same frames in both runs.' % (BIN, M0, MODES[0][1], M1, MODES[1][1]), '',
     '| spot | frame | black %% %s / %s | blown-out %% %s / %s | mean change | flicker events | result |' % (M0, M1, M0, M1), '|---|---|---|---|---|---|---|']
for name, label, start, shots, last in SPOTS:
    fo, ro = res[(name, M0)]; fp, rp = res[(name, M1)]
    for f in shots:
        a, b = '%s/%s_%s_f%d.png' % (OUT, name, M0, f), '%s/%s_%s_f%d.png' % (OUT, name, M1, f)
        if not (os.path.exists(a) and os.path.exists(b)): L.append('| %s | f%d | missing shot | | | %d / %d | %s |' % (label, f, fo, fp, rp[:40])); continue
        A, B = img(a), img(b)
        if A.shape != B.shape:   # different aspect: no pixel statistics, a side by side at the same height
            subprocess.run([FF, '-v', 'error', '-y', '-i', a, '-i', b, '-filter_complex', '[0]scale=-2:720[x];[1]scale=-2:720[y];[x][y]hstack', '%s/%s_f%d_before_after.png' % (OUT, name, f)])
            L.append('| %s | f%d | %dx%d / %dx%d | | | %d / %d | %s |' % (label, f, A.shape[1], A.shape[0], B.shape[1], B.shape[0], fo, fp, rp[:40])); continue
        la, lb = A @ [0.299, 0.587, 0.114], B @ [0.299, 0.587, 0.114]
        blk = ((la < 6).mean() * 100, (lb < 6).mean() * 100); blo = ((la > 250).mean() * 100, (lb > 250).mean() * 100)
        L.append('| %s | f%d | %.1f / %.1f | %.1f / %.1f | %.1f | %d / %d | %s |' % (label, f, blk[0], blk[1], blo[0], blo[1], np.abs(A - B).mean(), fo, fp, rp[:40]))
        subprocess.run([FF, '-v', 'error', '-y', '-i', a, '-i', b, '-filter_complex', 'hstack', '%s/%s_f%d_before_after.png' % (OUT, name, f)])
open(OUT + '/report.md', 'w').write('\n'.join(L) + '\n'); print('\n'.join(L))
