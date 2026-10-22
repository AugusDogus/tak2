#!/usr/bin/env python3
# state_cases.py BIN OUTDIR [--case NAME ...]: save-state loads through the REAL KEY PATH in windowed sessions (SDL key events pushed into the queue
# the shell reads: --key-at / --key-after), one short run per screen the load starts from. Muted, real time.
#   save:   load the L_ST1N3 level state, play, Cmd+S at f3600 (slot 1), keep recording the presented pictures (reference)
#   cases:  each launches fresh, reaches a screen, and presses Cmd+L. Most load from a frame counter ABOVE the saved one (the 2026-10-06 bug: the
#           presenter only showed frames above the last presented one, so the picture froze for (current - saved) frames, ~30 s, or stayed on
#           the main menu)
# A case passes when (1) the first frame is PRESENTED <= LIMIT_MS (2000) after the key press, and (2) the presented pictures after the load
# match the save run's pictures at the same game frames (48-cell thumbnails, mean abs diff < 20 at some frame within +40, the first frames
# after a load redraw the EFB copies). Memory hashes are not enough: they matched while the screen showed the menu.
import os, sys, re, subprocess, json, shutil, time, wave, struct
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
import numpy as np
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
BIN = os.path.abspath(sys.argv[1]); OUT = os.path.abspath(sys.argv[2])
ENV_DIR = os.path.join(os.path.dirname(BIN), 'env') if os.path.isdir(os.path.join(os.path.dirname(BIN), 'env')) else R + '/build/port/env'
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
FFMPEG = os.environ.get('TAK2_FFMPEG', R + '/.venv/lib/python3.14/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1')
for _c in (os.path.join(os.path.dirname(BIN), 'ffmpeg'), R + '/build/port/stable/ffmpeg'):
    if not os.path.exists(FFMPEG) and os.path.exists(_c): FFMPEG = _c
LIMIT_MS = float(os.environ.get('STATE_LOAD_LIMIT_MS', '2000'))
SAVE_F = 3600
CASES = {   # name: (extra args, description)
    'fresh_boot': (['--no-fmv', '--frames', '3800', '--key-at', '120:CMD_L'], 'fresh launch, boot screens, before any gameplay'),
    'logo_movie': (['--fmv', '--frames', '3800', '--key-movie', 'thq:3000:CMD_L'], 'during the THQ logo movie'),
    'intro_movie': (['--fmv', '--frames', '4000', '--press', '1300:START:4', '--press', '1900:A:4', '--key-movie', 'Tak2_Intro:5000:CMD_L'], 'during the Tak2_Intro movie (A at f1900 skips the in-engine intro scene, then the movie plays)'),
    'intro_cutscene': (['--no-fmv', '--frames', '3800', '--key-at', '600:CMD_L'], 'during the in-engine intro cutscene (f548-642)'),
    'main_menu': (['--no-fmv', '--frames', '4400', '--press', '1300:START:4', '--key-at', '4000:CMD_L'], 'main menu, idling past the saved frame'),
    'pause_menu': (['--load-state', R + '/build/port/states/L_ST1N3.t2state', '--frames', '4400', '--press', '3500:START:4', '--key-at', '4000:CMD_L'], 'pause menu in the same level'),
    'other_level': (['--load-state', R + '/build/port/states/L_ST2RAA.t2state', '--frames', '4400', '--key-at', '4000:CMD_L'], 'gameplay in a different level (ST2RAA)'),
}
def rows(p):
    out = []
    if not os.path.exists(p): return out
    for l in open(p):
        if '|' not in l: continue
        h, rest = l.split('|', 1); h = h.split()
        try: out.append((int(h[0]), [float(x) for x in rest.split()[:48]]))
        except ValueError: pass
    return out
def audio_join(wavp, out):
    """the device output around each state load: no sample-to-sample jump far above the surrounding level, no energy burst, no under/overrun caused by it"""
    ev = [(m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4)), int(m.group(5))) for m in re.finditer(r'^\[audio\] hold (on|off) at device frame (\d+) rate (\d+) underruns (\d+) overruns (\d+)', out, re.M)]
    if not os.path.exists(wavp) or not ev: return False, 'no device capture / no hold events'
    w = wave.open(wavp); sr = w.getframerate(); n = w.getnframes(); x = np.frombuffer(w.readframes(n), dtype='<i2').astype(np.float32).reshape(-1, 2) / 32768.0
    msgs = []; ok = True
    ons = [e for e in ev if e[0] == 'on']; offs = [e for e in ev if e[0] == 'off']
    if not ons: return False, 'no hold around the load'
    on = ons[-1]; off = next((e for e in offs if e[1] >= on[1]), None)
    # the load can only touch the output from the fade-out on: 10 ms before the hold .. 200 ms after the release (fade-in 20 ms + prefill 100 ms). Samples
    # before the hold are ordinary playback produced ~100 ms (the ring latency) before the key press: music transients there are not the load's
    a = max(0, on[1] - int(0.01 * sr)); b = min(len(x), (off[1] if off else on[1]) + int(0.2 * sr))
    seg = x[a:b]
    if len(seg) < 10: return False, 'capture too short around the load'
    ctx = np.concatenate([x[max(0, a - sr):a], x[b:b + sr]])   # one second on each side
    dj = np.abs(np.diff(seg, axis=0)).max(); cj = np.percentile(np.abs(np.diff(ctx, axis=0)), 99.9) if len(ctx) > 100 else 0.0
    win = max(1, int(0.005 * sr)); e = np.sqrt(np.convolve((seg ** 2).mean(axis=1), np.ones(win) / win, mode='valid')).max() if len(seg) > win else 0
    ce = np.sqrt(np.convolve((ctx ** 2).mean(axis=1), np.ones(win) / win, mode='valid')) if len(ctx) > win else np.zeros(1)
    ce99 = np.percentile(ce, 99) if len(ce) else 0
    jump_bad = dj > max(3.0 * cj, 0.05)
    burst_bad = e > max(2.0 * ce99, 0.05)
    # under/overruns the LOAD caused: from the hold until 1 s after its release (runtime '[audio] post-load' line); ordinary playback underruns later
    # in the run (a busy machine) are not the load's. Older binaries without the line fall back to the end-of-run totals.
    post = re.search(r'^\[audio\] post-load at device frame \d+ underruns (\d+) overruns (\d+)', out, re.M)
    end = post or re.search(r'^\[audio\] ring: (\d+) underruns, (\d+) overruns', out, re.M)
    uo_bad = bool(end) and (int(end.group(1)) > on[3] or int(end.group(2)) > on[4])
    ok = not jump_bad and not burst_bad and not uo_bad
    return ok, 'max jump %.3f (surroundings 99.9%% %.3f)%s, max 5 ms RMS %.3f (surroundings 99%% %.3f)%s, under/overruns after the load %s' % (
        dj, cj, ' DISCONTINUITY' if jump_bad else '', e, ce99, ' BURST' if burst_bad else '',
        ('%d/%d' % (int(end.group(1)) - on[3], int(end.group(2)) - on[4])) if end else '?')

def run(name, args, d, frames_file):
    shutil.rmtree(OUT + '/card_' + name, ignore_errors=True); os.makedirs(OUT + '/card_' + name)
    env = dict(os.environ, TAK2_WINDOW_SIZE='640x480', TAK2_WINDOW_POS='0,40', TAK2_AUDIO_MUTE='1', TAK2_PLAY_AUDIO='1', TAK2_STATE_DIR=OUT + '/states', TAK2_FRAMEMEAN=frames_file, TAK2_DEVICE_WAV=d + '/%s_device.wav' % name, TAK2_FFMPEG=FFMPEG, TAK2_MOVIEDBG='1', TAK2_GATELOG='1', TAK2_FRAMESTATS='1', TAK2_BOT='3800:-864.6:15.35:0.3:40;7000:-120:6:0.2:0;14250:0:0:100000:0')
    if os.environ.get('STATE_CASES_OVERRIDES'): env.setdefault('TAK2_ENABLED_LIST', os.path.join(os.path.dirname(BIN), 'runtime', 'overrides_enabled.txt'))   # the runtime reads the list relative to its cwd (the case folder) otherwise: 0 overrides
    args = [a.replace('@OUT@', OUT) for a in args]
    cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO] + ([] if os.environ.get('TAK2_NO_WINDOWS') else ['--window']) + ['--card', '--card-dir', OUT + '/card_' + name] + (['--overrides'] if os.environ.get('STATE_CASES_OVERRIDES') else []) + args   # STATE_CASES_OVERRIDES=1: native overrides ON (the overrides-ON gate sets it; before 2026-10-11 these cases always ran OFF)   # with --no-card the game never queues the logo movies; a fresh card per run (with a card image already written the game skips the intro movie)
    try: r = run_own(cmd, cwd=d, env=env, capture_output=True, text=True, timeout=400); out = r.stdout + r.stderr
    except subprocess.TimeoutExpired as e: out = 'TIMEOUT'
    open(d + '/%s.log' % name, 'w').write(out); return out
def main():
    os.makedirs(OUT + '/states', exist_ok=True); os.makedirs(OUT + '/card', exist_ok=True)
    only = [sys.argv[i + 1] for i, a in enumerate(sys.argv) if a == '--case']
    ref_p = OUT + '/save_frames.txt'
    if not os.path.exists(OUT + '/states/slot1.t2s') or '--resave' in sys.argv:
        if os.path.exists(ref_p): os.remove(ref_p)
        out = run('save', ['--load-state', R + '/build/port/states/L_ST1N3.t2state', '--frames', str(SAVE_F + 400), '--key-at', '%d:CMD_S' % SAVE_F], OUT, ref_p)
        if not re.search(r'^\[state\] saved .* at frame', out, re.M): print(json.dumps({'save': [False, 'the save did not happen (Cmd+S)']})); return
    ref = {}
    for f, t in rows(ref_p): ref.setdefault(f, t)
    saved_f = int(re.search(r'at frame (\d+)', open(OUT + '/save.log').read()).group(1)) if os.path.exists(OUT + '/save.log') else SAVE_F
    res = {}
    for name, (args, desc) in CASES.items():
        if only and name not in only: continue
        ff = OUT + '/%s_frames.txt' % name
        if os.path.exists(ff): os.remove(ff)
        out = run(name, args, OUT, ff)
        req = re.search(r'^\[statekey\] load requested t=(\d+) ms', out, re.M)
        pres = re.search(r'^\[statekey\] first presented frame after the load f(\d+) t=(\d+) ms', out, re.M)
        loaded = re.search(r'^\[state\] loaded .*slot1\.t2s: frame (\d+)', out, re.M)
        if not req: res[name] = (False, '%s: the load key was not seen' % desc); continue
        if not loaded or not pres: res[name] = (False, '%s: no load / no frame presented after the load%s' % (desc, ' (HALT)' if 'HALT' in out else '')); continue
        ms = float(pres.group(2)) - float(req.group(1))
        # pictures after the load: rows appearing after the last row whose frame is below the restored frame's predecessor sequence
        rs = rows(ff); restored = int(loaded.group(1))
        # the load rewinds the frame counter when the screen was past the saved frame (a drop in the row sequence); otherwise the post-load rows
        # are the first ones above the restored frame
        drops = [i for i in range(1, len(rs)) if rs[i][0] < rs[i - 1][0]]
        post = rs[drops[-1]:] if drops else [r for r in rs if r[0] > restored]
        # the FIRST visible frame after the load must already be the correct picture (no load-in over the following frames)
        first = post[0] if post else None
        first_d = (sum(abs(a - b) for a, b in zip(first[1], ref[first[0]])) / len(first[1])) if first and first[0] in ref else None
        best = None; at = None
        for f, t in post[:60]:
            if f in ref and f <= restored + 40:
                dist = sum(abs(a - b) for a, b in zip(t, ref[f])) / len(t)
                if best is None or dist < best: best, at = dist, f
        pic_ok = first_d is not None and first_d < 5   # the first visible frame, not the best of the following ones
        if name.endswith('_movie') and 'ended by: state load requested' not in out: pic_ok = False; best = None; at = 'movie not interrupted by the load'
        aud_ok, aud_msg = audio_join(OUT + '/%s_device.wav' % name, out)
        ok = ms <= LIMIT_MS and pic_ok and aud_ok and 'HALT' not in out
        res[name] = (ok, '%s: key -> first visible frame %.0f ms (limit %.0f), first visible frame f%s vs save time: dist %s (< 5 needed; best within +40: %s); audio: %s' % (desc, ms, LIMIT_MS, first[0] if first else '-', ('%.1f' % first_d) if first_d is not None else '-', ('%.1f' % best) if best is not None else '-', aud_msg))
    json.dump(res, open(OUT + '/state_cases.json', 'w'), indent=1)
    for k, v in res.items(): print('%s %s %s' % ('PASS' if v[0] else 'FAIL', k, v[1]))
main()
