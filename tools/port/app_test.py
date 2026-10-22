#!/usr/bin/env python3
"""app_test.py [APP]: launch the personal Tak 2.app the way a double-click does (open -a), muted with the device output captured, and check:
title screen reached with audio, a save state (Cmd+S) and its load (Cmd+L), no_flicker (tools/port/flicker.py on every presented frame) and
picture_clean (the gate's reference shots: legal, title, title_pan, menu), then quit it with an Apple Event (Cmd+Q path) and require a clean exit.
The launcher runs against the test's OWN folder (TAK2_SUPPORT_DIR = build/port/app_test/support: card cloned from the player's, its own states,
logs and settings): the test's Cmd+S save once overwrote the player's save state slot 1 (2026-10-12 22:05). The test's settings live in
its own file (build/port/app_test/test_settings.json, passed as TAK2_SETTINGS): the player's settings.json and my_settings.json are never touched.
Refuses to run while a game from the app is running (it would quit the player's session)."""
import os, sys, re, time, subprocess, shutil, wave, json
import numpy as np
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
APP = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser('~/Downloads/Tak 2.app')
PLAYER = os.path.expanduser('~/Library/Application Support/Tak2 Port')   # read only: its memory card is cloned for the test
T = R + '/build/port/app_test'; shutil.rmtree(T, ignore_errors=True); os.makedirs(T + '/shots')
S = T + '/support'; os.makedirs(S + '/card'); os.makedirs(S + '/states')   # the launcher's whole folder for this test (never the player's)
for f in (os.listdir(PLAYER + '/card') if os.path.isdir(PLAYER + '/card') else []): subprocess.run(['cp', '-c', os.path.join(PLAYER, 'card', f), S + '/card/' + f], check=True)
FF = R + '/build/port/stable/ffmpeg'
SHOTS = [(300, 'legal', 12), (900, 'title', 12), (1200, 'title_pan', 12), (1400, 'menu', 12)]
def log(*a): print(time.strftime('[%H:%M:%S]'), *a, flush=True)

busy = subprocess.run(['pgrep', '-f', APP + '/Contents/'], capture_output=True, text=True).stdout.split()
if busy: sys.exit('refusing: %s is running (pid %s): never test while the player uses the app' % (APP, ' '.join(busy)))
# the test's own settings file (the launcher reads TAK2_SETTINGS instead of the player's files and writes only there)
setp = T + '/test_settings.json'
test_settings = {'preset': 'original', 'windowSize': '1280x960', 'internalRes': 1, 'msaa': 1, 'aniso': 0, 'lighting': 'original', 'fps60': False, 'aspect': '4:3', 'ssaoOn': False, 'bloomOn': False, 'gradeOn': False, 'sharpenOn': False, 'lastLevel': ''}   # original look: picture_clean compares against original-look references
json.dump(test_settings, open(setp, 'w'))
# 0. the launcher window: a plain double-click (no arguments) must bring it up; then it is quit with an Apple Event
os.makedirs(S, exist_ok=True)
ready = S + '/launcher_ready'
if os.path.exists(ready): os.remove(ready)
subprocess.run(['open', '-n', '-a', APP, '--env', 'TAK2_SUPPORT_DIR=' + S, '--env', 'TAK2_SETTINGS=' + setp], check=True)
t0 = time.time()
while time.time() - t0 < 30 and not os.path.exists(ready): time.sleep(0.5)
launcher_up = os.path.exists(ready)
subprocess.run(['osascript', '-e', 'tell application id "io.github.tak2port" to quit'], capture_output=True); time.sleep(2)
launcher_gone = subprocess.run(['pgrep', '-f', APP + '/Contents/MacOS/'], capture_output=True).returncode != 0
# 1. the game, started by the launcher with the test's settings file
before = set(os.listdir(S + '/states')) if os.path.isdir(S + '/states') else set()
runlog = S + '/last_run.log'; start_off = os.path.getsize(runlog) if os.path.exists(runlog) else 0
env = {'TAK2_SUPPORT_DIR': S, 'TAK2_SETTINGS': setp, 'TAK2_AUDIO_MUTE': '1', 'TAK2_DEVICE_WAV': T + '/device.wav', 'TAK2_FRAMEMEAN': T + '/frames.txt', 'TAK2_GATELOG': '1'}
cmd = ['open', '-n', '-a', APP] + sum((['--env', '%s=%s' % kv] for kv in env.items()), []) + ['--args', '--frames', '2600', '--press', '1300:START:4',
       '--screenshot', T + '/shots/f%d.png', '--shot-frames', ','.join(str(f) for f, _, _ in SHOTS), '--key-at', '1700:CMD_S', '--key-at', '1900:CMD_L']
log('launch:', ' '.join(cmd[:4]), '...'); subprocess.run(cmd, check=True)

def out():
    try:
        with open(runlog, errors='replace') as f: f.seek(start_off); return f.read()
    except OSError: return ''
def frame(o):
    m = re.findall(r'^\[gate\] f(\d+) ', o, re.M); return int(m[-1]) if m else 0
t0 = time.time(); gcmd = genv = ''
while time.time() - t0 < 300 and frame(out()) < 2200 and 'result:' not in out():
    if not gcmd:   # the game's command line and environment, read while it runs (the launcher passes the settings)
        pp = subprocess.run(['pgrep', '-f', APP + '/Contents/Resources/tak2'], capture_output=True, text=True).stdout.split()
        if pp:
            gcmd = subprocess.run(['ps', '-o', 'command=', '-p', pp[0]], capture_output=True, text=True).stdout
            genv = subprocess.run(['ps', 'eww', '-o', 'command=', '-p', pp[0]], capture_output=True, text=True).stdout
    time.sleep(2)
recs_dir = os.path.join(R, 'build/port/app_recs'); recs_before = set(os.listdir(recs_dir)) if os.path.isdir(recs_dir) else set()
subprocess.run(['osascript', '-l', 'JavaScript', '-e', 'ObjC.import("Foundation"); $.NSDistributedNotificationCenter.defaultCenter.postNotificationNameObjectUserInfoDeliverImmediately("io.github.tak2port.marker", $(), $(), true)'], capture_output=True)
time.sleep(1.5)
log('reached f%d after %.0f s; quitting with an Apple Event' % (frame(out()), time.time() - t0))
pid = subprocess.run(['pgrep', '-f', APP + '/Contents/Resources/tak2'], capture_output=True, text=True).stdout.split()

subprocess.run(['osascript', '-e', 'tell application id "io.github.tak2port" to quit'], capture_output=True)
t1 = time.time()
while time.time() - t1 < 30 and pid and subprocess.run(['ps', '-p', pid[0]], capture_output=True).returncode == 0: time.sleep(0.5)
alive = bool(pid) and subprocess.run(['ps', '-p', pid[0]], capture_output=True).returncode == 0
o = out(); open(T + '/log.txt', 'w').write(o)
# 2. Level Select: a second launch straight into a bundled level state (--load-state, as the launcher's Level Select does). Those states were made with the
# fast test clock (their clock is ~260 s ahead of their frame count); before the 2026-10-12 fix the game world then ran at ~0.2x speed for minutes.
recs_d = os.path.join(R, 'build/port/app_recs'); recs_pre = set(os.listdir(recs_d)) if os.path.isdir(recs_d) else set()   # this launch records too: its files are removed below so the marker check reads the first launch's recording
lv_state = APP + '/Contents/Resources/states/L_ST1D1.t2state'; lv_off = os.path.getsize(runlog) if os.path.exists(runlog) else 0
subprocess.run(['open', '-n', '-a', APP, '--env', 'TAK2_SUPPORT_DIR=' + S, '--env', 'TAK2_SETTINGS=' + setp, '--env', 'TAK2_AUDIO_MUTE=1', '--env', 'TAK2_GATELOG=1', '--args', '--load-state', lv_state, '--frames', '3900'], check=True)
t2 = time.time(); lv = ''
while time.time() - t2 < 120 and 'result:' not in lv:
    time.sleep(2)
    try:
        with open(runlog, errors='replace') as f: f.seek(lv_off); lv = f.read()
    except OSError: pass
open(T + '/log_level.txt', 'w').write(lv)
t3 = time.time()   # the game writes its .t2rec at exit: wait for the app to be gone, else that file survives the cleanup and the checks below read it
while time.time() - t3 < 30 and subprocess.run(['pgrep', '-f', APP + '/Contents/'], capture_output=True).returncode == 0: time.sleep(0.5)
time.sleep(1)
for f in (set(os.listdir(recs_d)) if os.path.isdir(recs_d) else set()) - recs_pre:
    if f.startswith('tak2_') and f.endswith('.json') and '--frames' in ' '.join(json.load(open(os.path.join(recs_d, f))).get('game_args', [])):
        for ext in ('.json', '.t2rec', '.markers.tsv'):
            try: os.remove(os.path.join(recs_d, f[:-5] + ext))
            except OSError: pass
def pres(txt, f0, f1):   # [present] lines (once a second): DISTINCT pictures/s (the presented image read back) and the game clock (guest s per real s)
    return [(int(m.group(1)), float(m.group(2)), float(m.group(3))) for m in re.finditer(r'^\[present\] f(\d+) DISTINCT pictures ([0-9.]+)/s .*?game clock ([0-9.]+)x', txt, re.M) if f0 <= int(m.group(1)) <= f1]
def fps_check(rows, what):
    if not rows: return (False, '%s: no [present] lines' % what)
    d = sorted(r[1] for r in rows); c = sorted(r[2] for r in rows); md, mc = d[len(d) // 2], c[len(c) // 2]
    return (md >= 25 and 0.95 <= mc <= 1.05, '%s: DISTINCT pictures %.1f/s, game clock %.2fx (median of %d s; need >= 25/s and 0.95-1.05x)' % (what, md, mc, len(rows)))
res = {}
res['launcher_window'] = (launcher_up and launcher_gone, 'window came up %s, quit %s' % ('yes' if launcher_up else 'NO', 'cleanly' if launcher_gone else 'NOT (still running)'))
want = ['--msaa 1', '--aniso 0', '--scale 1']
recs = sorted([f for f in (os.listdir(recs_dir) if os.path.isdir(recs_dir) else []) if f.endswith('.t2rec')], key=lambda f: os.path.getmtime(os.path.join(recs_dir, f)))
rec = os.path.join(recs_dir, recs[-1]) if recs else None
hdr = open(rec, 'rb').read(7) if rec and os.path.getsize(rec) >= 7 else b''
mk = (rec[:-6] + '.markers.tsv') if rec else None
mlines = [l for l in open(mk).read().splitlines()[1:] if l.strip()] if mk and os.path.exists(mk) else []
res['recording'] = (hdr == b'T2REC2\n' and os.path.exists(rec[:-6] + '.json'), '%s (%d bytes, header %r)' % (os.path.basename(rec) if rec else 'none', os.path.getsize(rec) if rec else 0, hdr))
mf = int(mlines[-1].split('\t')[1]) if mlines and mlines[-1].split('\t')[1].isdigit() else -1
res['marker'] = (mf >= 2100, 'marker: %s (sent when the log showed >= f2200; must carry a frame >= 2100)' % (mlines[-1].replace('\t', ' | ') if mlines else 'none'))
hk = open(S + '/hotkey_status').read().strip() if os.path.exists(S + '/hotkey_status') else 'no status file'
own_rec = bool(rec) and os.path.exists(rec[:-6] + '.json') and '--frames' in ' '.join(json.load(open(rec[:-6] + '.json')).get('game_args', []))   # only a recording of this test's own launch (it passes --frames): never a player's session running at the same time
if rec and own_rec:   # the test's own recording is not a session of the player's: remove it (after it was checked above)
    for ext in ('.t2rec', '.json', '.markers.tsv'):
        try: os.remove(rec[:-6] + ext)
        except OSError: pass
res['cmd_m_hotkey'] = ('status 0 ' in hk, hk[:60])
res['settings_applied'] = (all(w in gcmd for w in want) and '--lighting' not in gcmd and '--look' not in gcmd and 'TAK2_WINDOW_SIZE=1280x960' in genv, 'game started with %s; window size %s' % (' '.join(w for w in want if w in gcmd) or 'none of ' + ' '.join(want), '1280x960' if 'TAK2_WINDOW_SIZE=1280x960' in genv else 'NOT passed'))
res['clean_quit'] = (not alive and 'result:' in o and '*** signal' not in o, 'process %s; %s' % ('still running' if alive else 'exited', (re.findall(r'^result: .*', o, re.M) or ['no result line'])[-1][:80]))
res['title_reached'] = (frame(o) >= 900 and os.path.exists(T + '/shots/f900.png'), 'frames shown %d' % frame(o))
au = 0.0
if os.path.exists(T + '/device.wav'):
    w = wave.open(T + '/device.wav'); sr = w.getframerate(); x = np.frombuffer(w.readframes(w.getnframes()), dtype='<i2').astype(np.float32)
    win = 5 * sr * 2   # the logo movies' audio bypasses the game's ring (silent in this capture): the loudest 5 s window is the title music
    au = max([float(np.sqrt((x[i:i + win] ** 2).mean())) for i in range(0, max(1, len(x) - win), win)] or [0.0])
res['audio'] = (au >= 300, 'device output: loudest 5 s window RMS %.0f (title music; speakers muted, output captured)' % au)
sv = re.search(r'^\[state\] saved (\S+)', o, re.M); ld = re.search(r'^\[state\] loaded ', o, re.M)
res['save_load'] = (bool(sv) and bool(ld), 'save %s, load %s' % ('yes' if sv else 'no', 'yes' if ld else 'no'))
fl = subprocess.run([sys.executable, R + '/tools/port/flicker.py', T + '/frames.txt'], capture_output=True, text=True).stdout.strip()
m = re.search(r'(\d+) flicker events', fl); nfl = int(m.group(1)) if m else -1
res['no_flicker'] = (0 <= nfl <= 3, fl.split('\n')[-1][:120] if fl else 'no frames')
def img(p):
    r = subprocess.run([FF, '-v', 'error', '-i', p, '-vf', 'scale=480:360', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True)
    return np.frombuffer(r.stdout, np.uint8).reshape(360, 480, 3).astype(int) if len(r.stdout) == 360 * 480 * 3 else None
pc = []; ok = True
for f, nm, tol in SHOTS:
    A = img(T + '/shots/f%d.png' % f) if os.path.exists(T + '/shots/f%d.png' % f) else None; B = img(R + '/docs/port/shots/gate/%s.png' % nm)
    if A is None or B is None: pc.append('%s: missing' % nm); ok = False; continue
    dd = np.abs(A - B); mm, frac = float(dd.mean()), float((dd.max(2) > 40).mean() * 100); g = mm < tol and frac < 8; ok &= g
    pc.append('%s %.1f/%d %.1f%%%s' % (nm, mm, tol, frac, '' if g else ' FAIL'))
res['picture_clean'] = (ok, ', '.join(pc))
res['fps_boot'] = fps_check(pres(o, 1000, 1300), 'from boot, title screen f1000-1300')
res['fps_level_select'] = fps_check(pres(lv, 3360, 3900), 'Level Select L_ST1D1 f3360-3900')
ms = re.search(r'^\[audio\] start: (\d+) underruns in the first 2 s', lv, re.M)   # the game is muted but its audio ring runs as for the player
res['audio_after_load'] = (bool(ms) and ms.group(1) == '0', 'Level Select launch: %s underruns in the first 2 s of playback (speakers held for the first frames, then a prefilled ring and a 100 ms fade-in)' % (ms.group(1) if ms else 'no [audio] start line:'))
new = (set(os.listdir(S + '/states')) if os.path.isdir(S + '/states') else set()) - before
for n in new: os.remove(os.path.join(S + '/states', n))
res['cleanup'] = (True, 'removed the test\'s state files: %s' % (sorted(new) or 'none'))
for k, (g, txt) in res.items(): print('%-5s %-14s %s' % ('PASS' if g else 'FAIL', k, txt))
json.dump({k: {'ok': v[0], 'text': v[1]} for k, v in res.items()}, open(T + '/result.json', 'w'), indent=1)
print('APP TEST: %s' % ('PASS' if all(v[0] for k, v in res.items()) else 'FAIL'))
