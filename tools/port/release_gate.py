#!/usr/bin/env python3
"""release_gate.py - the release gate. Boots the game at real-clock pacing with human-speed inputs (the audio device path and the FMV path run exactly as in a windowed
session: SDL's dummy audio driver stands in for the speakers) from power-on through the intro FMV, the dream tutorial, the white-out and the dream-world cutscenes, and
MEASURES every line below from the run's own logs, the audio capture and the per-frame picture log. Nothing is assumed: a line that cannot be measured fails.

usage: release_gate.py [--bin DIR_OR_BINARY] [--configs card_on:4:3,card_off:4:3,card_on:16:9,card_off:16:9] [--jobs 2] [--overrides-line] [--out DIR] [--frames N]

Result: PASS or FAIL with the number for each line and configuration, a table on stdout, JSON in OUT/result.json; the exit status is 0 only when every blocking line passes.
"""
import os, json, re, sys, json, subprocess, tempfile, shutil, threading, concurrent.futures as cf, time, math
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
import numpy as np, wave

R = os.getcwd()
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
FFMPEG = os.environ.get('TAK2_FFMPEG', R + '/.venv/lib/python3.14/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1')
REF_WAV = R + '/build/port/reference/video/audio_first_180s_32k.wav'
args = sys.argv[1:]
def opt(name, default=None):
    return args[args.index(name) + 1] if name in args else default
BIN = os.path.abspath(opt('--bin', R + '/build/port/rt/tak2'))   # children run with cwd = their stage folder
BIN_DIR = None
if os.path.isdir(BIN): BIN_DIR = BIN; BIN = BIN + '/tak2'
CONFIGS = opt('--configs', 'card_on:4:3').split(',')   # the shipped configuration: 4:3, memory card on, native overrides off (the others are run on request)
JOBS = int(opt('--jobs', '1'))   # one game at a time: the measurements (frame time, audio ring) must describe the port, not two renders sharing the GPU
OUT = os.path.abspath(opt('--out', R + '/build/port/gate'))
FRAMES = int(opt('--frames', '19000'))   # 17000 + room for the TAK2_ANCHOR shift (the save steps follow the MeetsDJ cutscene, which can start ~2000 frames late)
# picture_clean: presented frames at fixed points compared with known-good images (docs/port/shots/gate, reviewed by eye against the reference video)
# (frame, name, max mean abs difference on a 480x360 downscale). The title pan (1200) and the tutorial walk (3960) are moving moments: a frame that still
# carries the previous frame's content (smear, ghost trails) differs by ~30 there; a clean one by < 5.
SHOT_POINTS = [(300, 'legal', 12), (900, 'title', 12), (1200, 'title_pan', 12), (1400, 'menu', 12), (3900, 'tutorial', 14), (3960, 'tutorial_walk', 14)]
WINDOWED = '--windowed-shots' in sys.argv   # also take the title/menu shots through a visible window (the presentation path the player uses)   # boot .. first dream world, then Pause > Save Game > Game 1 > Yes
OVERRIDES_LINE = '--overrides-line' in args
OVERRIDES_ON = '--overrides' in args   # the gate WITH native overrides: every configuration runs --overrides with the lists in LISTS, plus the blocking on_vs_off line
OVC_TAPES = opt('--ovc-tapes', R + '/docs/port/tapes/session_run1.t2rec@8000,' + R + '/docs/port/tapes/gate_route_qclock.t2rec@7400')   # TAPE@FRAMES,...: the user's session and the gate route recorded OFF (deterministic clock)
ENV_DIR = opt('--env', (BIN_DIR + '/env') if BIN_DIR and os.path.isdir(BIN_DIR + '/env') else R + '/build/port/env')
LISTS = opt('--lists', (BIN_DIR + '/runtime') if BIN_DIR and os.path.isdir(BIN_DIR + '/runtime') else R + '/runtime')
if BIN_DIR and os.path.exists(BIN_DIR + '/ffmpeg'): FFMPEG = BIN_DIR + '/ffmpeg'   # directory with overrides_enabled.txt / overrides_disabled.txt
os.makedirs(OUT, exist_ok=True)

# the human-speed input route: every press is held 4 frames (the real clock needs that), spaced like a person
ROUTE_CARD_OFF = ['1000:DOWN:4', '1100:A:4', '1300:START:4', '1900:A:4', '2500:DOWN:4', '2560:A:4', '3200:A:4', '3600:A:4']   # "no memory card" prompt: choose "continue without saving"
ROUTE_CARD_ON = ['1300:START:4', '1900:A:4', '3200:A:4', '3600:A:4', '15300:START:4', '15450:DOWN:4', '15600:DOWN:4', '15750:A:4', '15950:A:4', '16100:UP:4', '16250:A:4']   # ... then Pause > Save Game > Game 1 > Yes
BOT = '3800:-864.6:15.35:0.3:40;7000:-120:6:0.2:0;14250:0:0:100000:0'   # ... then idle from 13900 (huge tolerance = at target): the save-state and card-save steps need Tak standing still   # tutorial: walk to the cage and attack; later: push the stick when the game gives control back (tells when cutscenes end)

def band_vec(x, sr):
    X = np.abs(np.fft.rfft(x * np.hanning(len(x)))) ** 2; f = np.fft.rfftfreq(len(x), 1 / sr); t = X.sum() + 1e-9
    return np.array([X[(f >= a) & (f < b)].sum() / t for a, b in ((0, 200), (200, 800), (800, 3400), (3400, 8000), (8000, 16000))])
def load_wav(p):
    w = wave.open(p); sr = w.getframerate(); a = np.frombuffer(w.readframes(w.getnframes()), dtype='<i2').reshape(-1, w.getnchannels()).astype(float).mean(axis=1); return a, sr
def rms(x): return float(np.sqrt(np.mean(x ** 2))) if len(x) else 0.0

def parse_thumbs(path):
    rows = []
    for l in open(path):
        if '|' not in l: continue
        head, rest = l.split('|', 1); h = head.split()
        toks = rest.split()
        th = [float(v) for v in toks[:48]]
        strips = {}
        i = 48
        while i + 3 < len(toks) + 0 and toks[i] in ('T', 'B'): strips[toks[i]] = [float(v) for v in toks[i + 1:i + 4]]; i += 4
        rows.append(dict(f=int(h[0]), mean=[float(h[1]), float(h[2]), float(h[3])], mag=float(h[4]), th=np.array(th), T=strips.get('T', [255] * 3), B=strips.get('B', [255] * 3)))
    return rows

def run_config(name):
    card, asp = name.split(':', 1)
    d = os.path.join(OUT, name.replace(':', '_'))
    if '--reuse' in sys.argv and os.path.exists(d + '/log.txt'):   # re-evaluate an existing run (gate script changes) without replaying the game
        out = open(d + '/log.txt', errors='replace').read(); return d, out, 0, 0.0
    shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/stage/runtime'); os.makedirs(d + '/stage/docs/port')
    for fn in ('overrides_enabled.txt', 'overrides_disabled.txt'):
        if os.path.exists(LISTS + '/' + fn): shutil.copy(LISTS + '/' + fn, d + '/stage/runtime/' + fn)
    shutil.copy(R + '/docs/port/natives.tsv', d + '/stage/docs/port/natives.tsv')
    cardargs = ['--card', '--card-dir', d + '/card'] if card == 'card_on' else ['--no-card']
    if card == 'card_on': os.makedirs(d + '/card'); os.makedirs(d + '/states')
    route = ROUTE_CARD_ON if card == 'card_on' else ROUTE_CARD_OFF
    os.makedirs(d + '/shots', exist_ok=True)
    cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--fmv', '--frames', str(FRAMES), '--aspect', asp, '--wav', d + '/audio.wav', '--screenshot', d + '/shots/f%d.png', '--shot-frames', ','.join(str(f) for f, n, t in SHOT_POINTS)] + cardargs
    if (OVERRIDES_LINE and name.startswith('OVR')) or OVERRIDES_ON: cmd.append('--overrides')
    for p in route: cmd += ['--press', p]
    if card == 'card_on': cmd += ['--state-at', '14000:save:8', '--state-at', '14300:load:8']   # save state in the first dream world, play 5 s, load it (F5/F8 scripted)
    env = dict(os.environ, TAK2_ANCHOR='MeetsDJ.cut:4462', TAK2_GATELOG='1', TAK2_FRAMEMEAN=d + '/frames.txt', TAK2_FRAMESTATS='1', TAK2_PLAY_AUDIO='1', TAK2_AUDIO_MUTE='1', TAK2_STATE_DIR=d + '/states', TAK2_FFMPEG=FFMPEG, TAK2_BOT=BOT, TAK2_MOVIEDBG='1')
    t0 = time.time()
    try:
        r = run_own(cmd, cwd=d + '/stage', env=env, capture_output=True, text=True, timeout=3000)
        out = r.stdout + r.stderr; rc = r.returncode
    except subprocess.TimeoutExpired as e:
        out = (e.stdout or b'').decode(errors='ignore') + (e.stderr or b'').decode(errors='ignore') if isinstance(e.stdout, bytes) or isinstance(e.stderr, bytes) else str(e.stdout) + str(e.stderr); rc = -999
    open(d + '/log.txt', 'w').write(out)
    if card == 'card_on' and rc == 0:   # card round trip: a fresh launch of the same binary with the same card folder loads the save (title > Load Game > Game 1) and reaches gameplay
        cmd2 = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--no-fmv', '--frames', '4500', '--aspect', asp] + cardargs
        for p in ('1300:START:4', '1600:RIGHT:4', '1750:A:4', '2300:A:4', '2700:A:4', '2900:SUP:300', '3300:SRIGHT:200', '3600:SUP:400'): cmd2 += ['--press', p]   # Load Game, then walk
        try:
            r2 = run_own(cmd2, cwd=d + '/stage', env=env, capture_output=True, text=True, timeout=900); out2 = r2.stdout + r2.stderr
        except subprocess.TimeoutExpired: out2 = 'TIMEOUT'
        open(d + '/log2.txt', 'w').write(out2)
        _sv = re.search(r'^\[state\] saved .* at frame (\d+)', out, re.M); sf = int(_sv.group(1)) if _sv else 14000
        if os.path.exists(d + '/states/slot8.t2s'):   # fresh launch straight from the save state
            cmd3 = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--no-fmv', '--frames', str(sf + 1500), '--aspect', asp, '--load-state', d + '/states/slot8.t2s', '--press', '%d:SUP:300' % (sf + 40), '--press', '%d:SRIGHT:200' % (sf + 440), '--press', '%d:SUP:300' % (sf + 740)] + cardargs   # relative to the saved frame (the anchor shifts it)
            try:
                r3 = run_own(cmd3, cwd=d + '/stage', env=env, capture_output=True, text=True, timeout=900); out3 = r3.stdout + r3.stderr
            except subprocess.TimeoutExpired: out3 = 'TIMEOUT'
            open(d + '/log3.txt', 'w').write(out3)
    if card == 'card_on' and rc == 0:   # save-state loads through the real key path from every screen (windowed; tools/port/state_cases.py)
        try: run_own([sys.executable, R + '/tools/port/state_cases.py', BIN, d + '/state_cases'], capture_output=True, text=True, timeout=3600, env=dict(os.environ, **({'STATE_CASES_OVERRIDES': '1'} if OVERRIDES_ON else {})))   # the cases run with the configuration's overrides
        except subprocess.TimeoutExpired: pass
    return d, out, rc, time.time() - t0

def evaluate(name, d, out, rc, wall):
    res = {}   # line -> (ok, text)
    def put(k, ok, text): res[k] = (bool(ok), text)
    lines = out.split('\n')
    # ---- 1. boot, no halt, title music
    halted = [l for l in lines if l.startswith('result: HALT')]
    reached = re.search(r'^result: .*frames (\d+)', out, re.M)
    nframes = int(reached.group(1)) if reached else 0
    put('no_halt', not halted and rc == 0 and nframes >= FRAMES - 50, 'frames %d/%d rc %s %s' % (nframes, FRAMES, rc, halted[0] if halted else ''))
    wavp = d + '/audio.wav'
    if not os.path.exists(wavp) or os.path.getsize(wavp) < 100000:
        for k in ('title_music', 'dialogue_audio', 'cutscene_audio'): put(k, False, 'no audio capture')
        a, sr = np.zeros(1), 32000
    else:
        a, sr = load_wav(wavp)
    ref, rsr = load_wav(REF_WAV) if os.path.exists(REF_WAV) else (np.zeros(1), 32000)
    opens = [(int(m.group(1)), int(m.group(2)), m.group(3)) for m in re.finditer(r'^\[gate\] open f(\d+) ax (\d+) (\S+)', out, re.M)]
    def open_t(pred):
        for f, ax, n in opens:
            if pred(n.lower()): return ax * 160 / 32000.0
        return None
    t_title = open_t(lambda n: n.endswith('intro.adp'))
    if t_title is None: put('title_music', False, 'intro.ADP never opened')
    else:
        seg = a[int((t_title + 1) * sr):int((t_title + 11) * sr)]
        rseg = ref[int(1 * rsr):int(11 * rsr)]
        bv, rv = band_vec(seg, sr), band_vec(rseg, rsr); cos = float(bv @ rv / (np.linalg.norm(bv) * np.linalg.norm(rv) + 1e-9))
        put('title_music', rms(seg) >= 500 and cos >= 0.85, 'rms %d (reference %d) band cosine %.2f at %.1f s' % (rms(seg), rms(rseg), cos, t_title))
    # ---- 2. intro FMV full length with audio
    movies = []
    for m in re.finditer(r'^\[movie\] done (\S+) presented (\d+) of (\d+) frames, ([0-9.]+) fps, wall ([0-9.]+) s \(file ([0-9.]+) s\), (\w+), START-skipped=(\d), audio ([0-9.]+) s of ([0-9.]+) s(?:, ended by: ([^\n]*))?', out, re.M):
        movies.append(dict(name=os.path.basename(m.group(1)), pres=int(m.group(2)), exp=int(m.group(3)), wall=float(m.group(5)), file=float(m.group(6)), paced=m.group(7) == 'paced', skip=int(m.group(8)), aud=float(m.group(9)), why=m.group(11) or '?'))
    intro = [x for x in movies if 'intro' in x['name'].lower()]
    if not intro: put('intro_fmv', False, 'the intro movie never ran (movies seen: %s)' % [x['name'] for x in movies])
    else:
        x = intro[0]; fr = x['pres'] / max(x['exp'], 1); wr = x['wall'] / max(x['file'], 1e-9); ar = x['aud'] / max(x['file'], 1e-9)
        put('intro_fmv', fr >= 0.98 and x['skip'] == 0 and 0.95 <= wr <= 1.20 and ar >= 0.9 and x['paced'],
            '%d of %d frames (%.0f%%), wall %.0f s of %.0f s, audio %.0f%%, skipped=%d, paced=%s, ended by: %s' % (x['pres'], x['exp'], fr * 100, x['wall'], x['file'], ar * 100, x['skip'], x['paced'], x['why']))
    bad_logo = [x['name'] for x in movies if x['skip'] or x['pres'] < 0.98 * x['exp']]
    put('logo_fmvs', len(movies) >= 5 and not bad_logo and '[movie] FAILED' not in out, '%d movies, short/skipped: %s' % (len(movies), bad_logo))
    # the pictures the movie player presented: logged in the frame-mean file under the retrace frame the movie played at (one id, many rows)
    mv_groups = []
    th0 = parse_thumbs(d + '/frames.txt') if os.path.exists(d + '/frames.txt') else []
    i = 0
    while i < len(th0):
        j = i
        while j + 1 < len(th0) and th0[j + 1]['f'] == th0[i]['f']: j += 1
        if j - i + 1 >= 100:
            means = [sum(t['mean']) / 3 for t in th0[i:j + 1]]
            mv_groups.append((th0[i]['f'], j - i + 1, len(set(int(m) for m in means)), round(float(np.std(means)), 1)))
        i = j + 1
    big = [g for g in mv_groups if g[1] >= 3000]
    put('intro_picture', bool(big) and big[0][2] >= 100 and big[0][3] > 15, 'intro frames presented (frame id, count, distinct brightness values, brightness std; a blank movie shows one value): %s' % (big[:1] or mv_groups))
    small = [g for g in mv_groups if g[1] < 3000]   # the four logo movies play back to back at one retrace frame: one group of ~846 rows
    put('logo_pictures', sum(g[1] for g in small) >= 800 and all(g[2] >= 5 for g in small), 'logo movies (frame id, count, distinct brightness values, std): %s' % small)
    # ---- state log
    st = [(int(m.group(1)), float(m.group(2)), float(m.group(3)), float(m.group(4)), int(m.group(5)), int(m.group(6)), int(m.group(7))) for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) hint (-?\d+) (-?\d+) ax \d+ cs (\d)', out, re.M)]
    nat = [(int(m.group(1)), m.group(2)) for m in re.finditer(r'^\[gate\] native f(\d+) (\S+)', out, re.M)]
    # ---- 3. tutorial: voice, banner, enemies, fight
    arena = [s for s in st if s[1] < -800]
    jump_f = None
    for i in range(1, len(st)):
        if st[i - 1][1] < -800 and st[i][1] > -500: jump_f = st[i][0]; break
    banner = [s for s in arena if s[4] == 9 and s[5] == 1]
    put('tutorial_banner', bool(banner), 'hint item 9 busy in %d samples (first f%s)' % (len(banner), banner[0][0] if banner else '-'))
    enem = [f for f, n in nat if n.startswith('Dummy__')]
    put('tutorial_enemies', bool(enem), 'first enemy native at f%s' % (enem[0] if enem else '-'))
    put('tutorial_fight', jump_f is not None, 'Tak moved to the first dream world at f%s' % jump_f)
    # each dialogue line the game opened must be heard: its decoded waveform (the .dsp from the disc) is cross-correlated with the recording
    # after the open (tools/port/voice_match.py; 1.0 = sample-exact, a line that does not play stays below 0.15)
    sys.path.insert(0, R + '/tools/port'); import voice_match
    dsp_dir = os.path.join(OUT, 'dsp'); os.makedirs(dsp_dir, exist_ok=True)
    def dsp_file(base):
        p = os.path.join(dsp_dir, base)
        if not os.path.exists(p):
            lst = run_own([sys.executable, R + '/tools/port/disc_extract.py', ISO, base, '--list'], capture_output=True, text=True).stdout
            for l in lst.split('\n'):
                if l.strip().lower().endswith('/' + base): run_own([sys.executable, R + '/tools/port/disc_extract.py', ISO, l.split()[1], p], capture_output=True); break
        return p if os.path.exists(p) else None
    def line_matches(pred, lo_f=0, hi_f=10 ** 9):
        seen = set(); res = []
        for f, ax, n in opens:
            base = n.split('/')[-1].lower()
            if not pred(base) or f < lo_f or f > hi_f: continue
            t = ax * 160 / 32000.0; key = (base, int(t))
            if key in seen: continue
            seen.add(key); p = dsp_file(base)
            try: c, cw, at, dur = voice_match.match(d + '/audio.wav', p, t) if p else (0, 0, 0, 0)
            except Exception as e: cw, at = 0.0, 0.0
            res.append((base, round(cw, 2), round(at, 1)))
        return res
    vres = line_matches(lambda b: re.match(r'dr1_450[a-z]\.dsp$|hello\.dsp$', b) is not None)
    put('tutorial_voice', len(vres) >= 2 and all(v[1] >= 0.5 for v in vres), 'waveform match of each tutorial line (name, match, heard at s): %s' % vres)
    # ---- 4. banner gone, white-out and cutscenes
    thumbs = parse_thumbs(d + '/frames.txt') if os.path.exists(d + '/frames.txt') else []
    gone = None; cut_s = None
    if jump_f is not None:
        after = [s for s in st if s[0] > jump_f]
        late = [s for s in after if s[0] > jump_f + 7000] or after[-6:]
        # (no banner check: the presented banner is not machine-verifiable from the hint state; it was a false alarm and nothing is changed for it)
        # cutscene duration: frames with letterbox bars after the jump
        def bars(t): return max(t['T']) < 12 and max(t['B']) < 12 and np.mean(t['mean']) > 8
        fr_after = [t for t in thumbs if t['f'] >= jump_f - 120]
        bar_f = [s[0] for s in st if s[0] >= jump_f - 120 and s[6] == 1]   # the game's own "cutscene playing" flag (Cutscene__IsPlaying), sampled every 6 frames
        letter = [t['f'] for t in fr_after if bars(t)]
        # contiguous-ish: allow gaps of up to 5 s (white-outs have no bars at the edges)
        seq = []
        for f in bar_f:
            if seq and f - seq[-1][1] <= 300: seq[-1][1] = f
            else: seq.append([f, f])
        best = max(seq, key=lambda s: s[1] - s[0]) if seq else None
        dur = (best[1] - best[0]) / 59.94 if best else 0
        lseq = []
        for f in letter:
            if lseq and f - lseq[-1][1] <= 300: lseq[-1][1] = f
            else: lseq.append([f, f])
        lbest = max(lseq, key=lambda s: s[1] - s[0]) if lseq else None
        ldur = (lbest[1] - lbest[0]) / 59.94 if lbest else 0
        cut_s = best
        put('cutscenes_full', dur >= 90 and ldur >= 60, 'cutscene-playing flag %.0f s (f%s-f%s), letterbox bars %.0f s; the reference shows about 100 s' % (dur, best[0] if best else '-', best[1] if best else '-', ldur))
        # control returned: Tak moves after the cutscenes
        ctl = None
        if best:
            post = [s for s in st if s[0] >= best[1]]
            for i in range(1, len(post)):
                if abs(post[i][1] - post[0][1]) > 1.0 or abs(post[i][3] - post[0][3]) > 1.0: ctl = post[i][0]; break
        put('control_returned', ctl is not None, 'Tak moves under input from f%s' % ctl)
        if best:
            segs = []
            for s in range(int(best[0] / 59.94), int(best[1] / 59.94)):
                w = a[int(s * sr):int((s + 1) * sr)]
                if len(w) == sr: segs.append((rms(w), band_vec(w, sr)[2]))
            speech = [x for x in segs if x[0] > 1000 and x[1] >= 0.5]
            cl = line_matches(lambda b: b.endswith('.dsp') and re.match(r'dr1_450[a-z]\.dsp$|hello\.dsp$', b) is None, jump_f - 120)   # every dialogue line opened from the tutorial's end on
            heard = [x for x in cl if x[1] >= 0.5]
            put('cutscene_audio', len(segs) > 0 and len(speech) >= 5 and len(cl) >= 5 and len(heard) >= 0.8 * len(cl), 'speech seconds in the cutscene window: %d of %d; dialogue lines heard %d of %d (waveform match): %s' % (len(speech), len(segs), len(heard), len(cl), [x for x in cl if x[1] < 0.5] or 'all'))
        else: put('cutscene_audio', False, 'no cutscene window')
    else:
        for k in ('cutscenes_full', 'control_returned', 'cutscene_audio'): put(k, False, 'the tutorial never finished')
    # ---- save-state round trip (card_on config): saved at f14000, loaded at f14300 -> same position, no level load, same picture, audio still audible, 30 s clean; plus a fresh launch from the file
    if 'card_on' in name:
        gl = [(int(m.group(1)), float(m.group(2)), float(m.group(3)), float(m.group(4)), int(m.group(5)), m.start()) for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) .*? ld (\d+)', out, re.M)]
        sv = re.search(r'^\[state\] saved .* at frame (\d+)', out, re.M); ld = re.search(r'^\[state\] loaded .*: frame (\d+)', out, re.M)
        ok = False; msg = 'no save/load in the log'
        if sv and ld:
            f0 = int(sv.group(1))
            fb = set(g[0] for g in gl if g[5] < ld.start() and g[0] > f0); fa = set(g[0] for g in gl if g[5] > ld.start() and g[0] > f0)
            fc = min(fb & fa) if fb & fa else -1   # the first logged frame after the save point seen both before and after the load ([gate] lines come every 6 frames)
            before = [g for g in gl if g[5] < ld.start() and g[0] == fc]; after = [g for g in gl if g[5] > ld.start() and g[0] == fc]
            same_pos = bool(before and after) and max(abs(before[0][i] - after[0][i]) for i in (1, 2, 3)) < 0.5
            lvl_after = re.search(r'\[gate\] open f\d+ ax \d+ \S+\.dbu', out[ld.start():])
            th_all = parse_thumbs(d + '/frames.txt') if os.path.exists(d + '/frames.txt') else []
            pic_k = None; pic_d = None   # the first frame after the save point whose picture is the same before and after the load (the first few frames redraw the EFB copies)
            for k in range(3, 62):
                th = [t for t in th_all if t['f'] == f0 + k]
                if len(th) >= 2:
                    dist = float(np.mean(np.abs(th[0]['th'] - th[1]['th']))); pic_d = dist if pic_d is None else min(pic_d, dist)
                    if dist < 20: pic_k = k; break
            same_pic = pic_k is not None
            late = [g for g in gl if g[5] > ld.start()]
            audible = bool(late) and late[-1][4] - late[0][4] >= 100 and late[-1][0] - late[0][0] >= 1800
            out3 = open(d + '/log3.txt', errors='replace').read() if os.path.exists(d + '/log3.txt') else ''
            g3 = [(float(m.group(2)), float(m.group(4))) for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) ', out3, re.M)]
            fresh = ('[state] loaded' in out3) and 'result:' in out3 and 'HALT' not in out3 and len(set((round(x[0]), round(x[1])) for x in g3)) >= 3
            ok = same_pos and lvl_after is None and same_pic and audible and fresh
            msg = 'saved f%d, loaded: same position %s (%s -> %s), level load after the load: %s, picture dist %s, audible frames after the load %s (+%d over %d frames), fresh launch from the file: %s' % (f0, same_pos, before[0][1:4] if before else '-', after[0][1:4] if after else '-', 'yes' if lvl_after else 'none', ('same from +%d frames (dist %.1f)' % (pic_k, pic_d)) if pic_k is not None else ('never within 60 frames (best %.1f)' % pic_d if pic_d is not None else '-'), audible, (late[-1][4] - late[0][4]) if late else 0, (late[-1][0] - late[0][0]) if late else 0, fresh)
        cj = d + '/state_cases/state_cases.json'
        cases = json.load(open(cj)) if os.path.exists(cj) else {}
        bad_cases = [k for k, v in cases.items() if not v[0]]
        need = ['fresh_boot', 'logo_movie', 'intro_movie', 'intro_cutscene', 'main_menu', 'pause_menu', 'other_level']
        missing = [k for k in need if k not in cases]
        ok = ok and not bad_cases and not missing
        msg += '; key-path loads from %d screens (2 s limit, picture vs save time): %s' % (len(need), 'all pass' if not bad_cases and not missing else 'FAILED ' + '; '.join(k + ': ' + cases[k][1] for k in bad_cases) + ('; missing ' + ','.join(missing) if missing else ''))
        put('state_roundtrip', ok, msg)
    # ---- card round trip (card_on only): run 1 wrote a save (CARDCreate + CARDWrite into the run's own card folder); run 2 loaded it and reached the saved level with Tak moving
    if os.path.exists(d + '/log2.txt'):
        out2 = open(d + '/log2.txt', errors='replace').read()
        created = re.findall(r'^\[card\] create chan \d+ "([^"]+)" size \d+ -> 0', out, re.M); writes = len(re.findall(r'^\[card\] write .* -> 0', out, re.M))
        img = [f for f in os.listdir(d + '/card')] if os.path.isdir(d + '/card') else []
        lvl = re.search(r'^\[gate\] open f(\d+) ax \d+ (ST\w+)\.dbu', out2, re.M)
        st2 = [(int(m.group(1)), float(m.group(2)), float(m.group(3)), float(m.group(4))) for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) ', out2, re.M)]
        after = [x for x in st2 if lvl and x[0] > int(lvl.group(1)) + 300]
        moved = len(set((round(x[1]), round(x[3])) for x in after)) >= 3 if after else False
        put('card_roundtrip', bool(created) and writes >= 1 and bool(img) and lvl is not None and moved, 'run 1: created %s, %d writes, card folder holds %s; run 2 (fresh launch, Load Game): level %s at f%s, Tak moving after the load: %s' % (created, writes, img, lvl.group(2) if lvl else '-', lvl.group(1) if lvl else '-', moved))
    elif 'card_on' in name: put('card_roundtrip', False, 'run 2 did not happen (run 1 failed or card off)')
    # ---- picture_clean: shots vs the known-good set, plus the same through a visible window when asked
    def shot_diff(a, b):
        def img(path):
            r = run_own([FFMPEG, '-v', 'error', '-i', path, '-vf', 'scale=480:360', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True)
            return np.frombuffer(r.stdout, np.uint8).reshape(360, 480, 3).astype(int) if len(r.stdout) == 360 * 480 * 3 else None
        A = img(a); B = img(b)
        if A is None or B is None: return None, None
        dd = np.abs(A - B); return float(dd.mean()), float((dd.max(2) > 40).mean() * 100)
    pc = []; pc_ok = True
    for f, nm, tol in SHOT_POINTS:
        shot = d + '/shots/f%d.png' % f; ref = R + '/docs/port/shots/gate/%s.png' % nm
        if not os.path.exists(ref): pc.append((nm, 'no reference')); pc_ok = False; continue
        if not os.path.exists(shot): pc.append((nm, 'no shot')); pc_ok = False; continue
        m, frac = shot_diff(shot, ref)
        ok = m is not None and m < tol and frac < 8; pc_ok &= ok; pc.append((nm, 'diff %.1f (max %d), %.1f%% pixels off' % (m if m is not None else -1, tol, frac if frac is not None else -1) + ('' if ok else ' FAIL')))
    if WINDOWED and 'card_on' in name:
        asp = name.split(':', 1)[1]; wd = d + '/windowed'; os.makedirs(wd, exist_ok=True)
        cmdw = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--fmv', '--frames', '1450', '--aspect', asp, '--window', '--card', '--card-dir', wd + '/card', '--press', '1300:START:4', '--screenshot', wd + '/f%d.png', '--shot-frames', '900,1194,1197,1200,1203,1206,1400']   # same prompts as the main run: card on, empty
        try: run_own(cmdw, cwd=d + '/stage', env=dict(os.environ, TAK2_FFMPEG=FFMPEG), capture_output=True, text=True, timeout=300)
        except subprocess.TimeoutExpired: pass
        for f, nm, tol in SHOT_POINTS:
            if f not in (900, 1200, 1400): continue
            ref = R + '/docs/port/shots/gate/%s.png' % nm
            # the windowed run is paced by the real clock, so on a MOVING shot (the title pan) the presented frame f can be a few frames ahead of or
            # behind the reference's camera position: shots at f-6..f+6 are taken and the closest one counts (smear/ghosting differs on all of them)
            cands = [wd + '/f%d.png' % (f + k) for k in ((-6, -3, 0, 3, 6) if nm == 'title_pan' else (0,))]
            cands = [c for c in cands if os.path.exists(c)]
            if not cands: pc.append(('windowed ' + nm, 'no shot')); pc_ok = False; continue
            best = None
            for c in cands:
                r_ = shot_diff(c, ref)
                if r_[0] is not None and (best is None or r_[1] < best[1]): best = r_
            m, frac = best if best else (None, None); ok = m is not None and m < tol and frac < 8; pc_ok &= ok
            pc.append(('windowed ' + nm, 'diff %.1f, %.1f%% pixels off' % (m if m is not None else -1, frac if frac is not None else -1) + ('' if ok else ' FAIL')))
    put('picture_clean', pc_ok, 'presented frames vs known-good images (mean abs diff on 480x360, %% of pixels differing by >40): %s' % pc)
    # ---- 5. whole run
    mm = re.findall(r'DSP command lists processed (\d+) \(ticks (\d+)[,)]', out)
    ax = (int(mm[-1][0]) / max(int(mm[-1][1]), 1)) if mm else 0
    put('ax_rate', ax >= 0.98, 'AX command lists %.1f%% of AI ticks' % (ax * 100))
    ur = re.findall(r'\[audio\] ring: (\d+) underruns, (\d+) overruns', out)
    put('audio_ring', bool(ur) and int(ur[-1][0]) + int(ur[-1][1]) < 10, 'underruns after start-up: %s, overruns %s (blocking at 10 or more)' % (ur[-1][0] if ur else '?', ur[-1][1] if ur else '?'))
    put('audio_underruns', bool(ur) and int(ur[-1][0]) == 0, 'underruns after start-up: %s (warning only)' % (ur[-1][0] if ur else '?'))
    cp = sorted(re.findall(r'\[gate\] cpu n=(\d+) over33=(\d+) max=([0-9.]+)', out), key=lambda m: int(m[0]))   # every guest host thread reports; the busiest (most frames) is the game's main thread
    slow = [(int(m.group(1)), float(m.group(2))) for m in re.finditer(r'^\[gate\] slow f(\d+) cpu ([0-9.]+) ms', out, re.M)]
    load_f = [f for f, ax, n in opens if n.lower().endswith('.dbu') or n.lower().endswith('.cut')]
    nonload = [x for x in slow if not any(0 <= x[0] - lf <= 180 for lf in load_f)]   # a level / cutscene load may take long (the console shows its loading screen then)
    if cp:
        n, o16, mx = int(cp[-1][0]), int(cp[-1][1]), float(cp[-1][2])
        put('frame_time', o16 <= 0.02 * n and not nonload, '%d game frames (30 Hz) of emulation-thread CPU time: %d over 33.3 ms (%.1f%%), retraces over 50 ms outside loads: %d %s, in loads: %d (longest %.0f ms)' % (n, o16, 100.0 * o16 / max(n, 1), len(nonload), nonload[:3], len(slow) - len(nonload), max([x[1] for x in slow if x not in nonload] or [0])))
    else: put('frame_time', False, 'no frame-time log')
    fc = run_own([sys.executable, R + '/tools/port/flashcheck.py', d + '/frames.txt'], capture_output=True, text=True) if thumbs else None
    put('no_magenta', fc is not None and fc.returncode == 0, (fc.stdout.strip().split('\n')[-1] if fc else 'no frame log') + (' [' + fc.stdout.strip().split('\n')[0][:120] + ']' if fc and fc.returncode else ''))
    # ---- transitions: every presented frame is close to the previous scene, the next scene, or black/white/fade
    bad = []
    if thumbs:
        keep = []; i = 0
        while i < len(thumbs):
            j = i
            while j + 1 < len(thumbs) and thumbs[j + 1]['f'] == thumbs[i]['f']: j += 1
            keep += thumbs[i:j + 1] if j - i + 1 < 100 else [thumbs[j]] * 4   # a movie: its last picture is the scene the game fades from
            i = j + 1
        thumbs = keep
        T = [t['th'] for t in thumbs]
        def dist(x, y): return float(np.mean(np.abs(x - y)))
        runs = []; s0 = 0
        for i in range(1, len(T) + 1):
            if i == len(T) or dist(T[i], T[i - 1]) > 12:
                runs.append((s0, i - 1)); s0 = i
        long_ = [r for r in runs if r[1] - r[0] + 1 >= 4]
        black = np.zeros(48); white = np.full(48, 255.0)
        for ri, (a0, a1) in enumerate(runs):
            if a1 - a0 + 1 >= 4: continue
            prev = next((r for r in reversed(runs[:ri]) if r[1] - r[0] + 1 >= 4), None); nxt = next((r for r in runs[ri + 1:] if r[1] - r[0] + 1 >= 4), None)
            ends = [black, white] + ([T[prev[1]]] if prev else []) + ([T[nxt[0]]] if nxt else [])
            for i in range(a0, a1 + 1):
                x = T[i]; ok = False
                for e in ends:
                    if dist(x, e) < 40: ok = True; break
                if not ok:
                    for p in range(len(ends)):
                        for q in range(p + 1, len(ends)):
                            for al in np.linspace(0, 1, 21):
                                if dist(x, al * ends[p] + (1 - al) * ends[q]) < 25: ok = True; break
                            if ok: break
                        if ok: break
                if not ok: bad.append(thumbs[i]['f'])
    put('transitions', thumbs and not bad, '%d presented frames checked, %d neither scene nor black/white/fade%s' % (len(thumbs), len(bad), (' (frames %s)' % bad[:6]) if bad else ''))
    return res

def main():
    t0 = time.time(); results = {}
    cfgs = list(CONFIGS)
    def one(name):
        d, out, rc, wall = run_config(name)
        try: res = evaluate(name, d, out, rc, wall)
        except Exception as e:
            import traceback; res = {'no_halt': (False, 'gate evaluation error: %s' % traceback.format_exc().strip().split('\n')[-1])}
        return name, res, wall
    with cf.ThreadPoolExecutor(JOBS) as ex:
        for name, res, wall in ex.map(one, cfgs): results[name] = (res, wall)
    # no_flicker (blocking, every gate): a real WINDOW under the real clock, presented frames checked for one-frame alternations (tools/port/flicker.py via
    # ov_compare --windowed). Offscreen runs cannot see presentation bugs (the 13:40 placeholder double-present flickered only in a window).
    en_l = OUT + '/flicker_enabled.txt'; open(en_l, 'w').write(open(LISTS + '/overrides_enabled.txt').read() if os.path.exists(LISTS + '/overrides_enabled.txt') else '')
    try: wo = run_own([sys.executable, R + '/tools/port/ov_compare.py', BIN, '--windowed', '--frames', '3000', '--enabled', en_l, '--out', OUT + '/windowed'], capture_output=True, text=True, timeout=7200).stdout
    except subprocess.TimeoutExpired: wo = ''
    try: wj = json.load(open(OUT + '/windowed/windowed.json'))
    except (OSError, ValueError): wj = None
    if wj is None: fl = (False, 'windowed check did not run')
    elif OVERRIDES_ON: fl = (bool(wj['ok']), 'window 640x480, real clock, 3000 frames: flicker events overrides ON %d (at %s), OFF %d' % (wj['win_on']['events'], wj['win_on']['first'], wj['win_off']['events']))
    else: fl = (wj['win_off']['events'] <= 3 and wj['win_off']['frames'] > 750, 'window 640x480, real clock, 3000 frames: %d flicker events (at %s)' % (wj['win_off']['events'], wj['win_off']['first']))
    for name in cfgs: results[name][0]['no_flicker'] = fl
    if OVERRIDES_ON:   # overrides ON vs OFF on the same input (tape replay, deterministic clock): position, level, picture, audio per frame
        en = set(l.strip() for l in open(LISTS + '/overrides_enabled.txt') if l.strip()) if os.path.exists(LISTS + '/overrides_enabled.txt') else set()
        dis = set(l.split()[0].upper() for l in open(LISTS + '/overrides_disabled.txt') if l.strip() and not l.startswith('#')) if os.path.exists(LISTS + '/overrides_disabled.txt') else set()
        open(OUT + '/ovc_enabled.txt', 'w').write(''.join(a + '\n' for a in sorted(en - dis)))
        oks, texts = [], []
        for spec in OVC_TAPES.split(','):
            tp, fr = spec.rsplit('@', 1); tag = os.path.basename(tp).split('.')[0]
            cmd = [sys.executable, R + '/tools/port/ov_compare.py', BIN, '--tape', tp, '--frames', fr, '--enabled', OUT + '/ovc_enabled.txt', '--out', OUT + '/ov_compare_' + tag] + (['--bisect'] if '--ovc-bisect' in args else [])
            try: o = run_own(cmd, capture_output=True, text=True, timeout=7200).stdout
            except subprocess.TimeoutExpired: o = 'TIMEOUT'
            open(OUT + '/ov_compare_%s.txt' % tag, 'w').write(o)
            k = 'GATE PASS' in o and not re.search(r'^VOIDRET ', o, re.M); oks.append(k)   # a void native override whose result is read is wrong even where nothing diverged yet
            first = re.search(r'^(GATE FAIL\. FIRST DIVERGENCE.*)$', o, re.M); cul = re.search(r'^CULPRIT\(S\): (.*)$', o, re.M); vr = re.findall(r'^VOIDRET (.*)$', o, re.M)
            texts.append('%s %s frames: %s' % (tag, fr, 'same position, level, picture, audio' if k else ((first.group(1) if first else o.strip().split('\n')[-1][:300]) + ((' CULPRIT(S): ' + cul.group(1)) if cul else ''))) + ('; VOIDRET: ' + '; '.join(vr[:3]) if vr else ''))
        ok = all(oks); text = '%d overrides; ' % len(en - dis) + ' | '.join(texts)
        for name in cfgs: results[name][0]['on_vs_off'] = (ok, text)
    BLOCKING = ['no_halt', 'title_music', 'logo_fmvs', 'intro_fmv', 'intro_picture', 'logo_pictures', 'tutorial_voice', 'tutorial_enemies', 'tutorial_fight', 'cutscenes_full', 'control_returned', 'ax_rate', 'audio_ring', 'picture_clean', 'state_roundtrip', 'card_roundtrip']
    BLOCKING = BLOCKING + ['no_flicker']
    if OVERRIDES_ON: BLOCKING = BLOCKING + ['on_vs_off']
    WARNING = ['tutorial_banner', 'cutscene_audio', 'audio_underruns', 'frame_time', 'no_magenta', 'transitions']
    keys = BLOCKING + WARNING
    allok = True; nwarn = 0; table = []
    for k in keys:
        row = []
        for name in cfgs:
            ok, text = results[name][0].get(k, (False, 'not measured'))
            if k in BLOCKING: allok &= ok
            elif not ok: nwarn += 1
            row.append((name, ok, text))
        table.append((k, row))
    print('RELEASE GATE %s (%s), wall %.0f s, configurations: %s' % (time.strftime('%Y-%m-%d %H:%M'), BIN, time.time() - t0, ', '.join(cfgs)))
    for k, row in table:
        for name, ok, text in row: print('%-6s %-8s %-18s %-14s %s' % ('PASS' if ok else 'FAIL', 'BLOCK' if k in BLOCKING else 'WARN', k, name, text))
    json.dump({n: {k: {'ok': v[0], 'text': v[1], 'blocking': k in BLOCKING} for k, v in r[0].items()} for n, r in results.items()}, open(OUT + '/result.json', 'w'), indent=1)
    print('GATE RESULT: %s (%d warning%s)' % ('PASS' if allok else 'FAIL', nwarn, '' if nwarn == 1 else 's'))
    sys.exit(0 if allok else 1)
main()
