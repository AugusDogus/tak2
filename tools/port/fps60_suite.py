#!/usr/bin/env python3
"""fps60_suite.py run VARIANT [--bin DIR] [--tapes a,b] [--env K=V ...]: the 60 fps test suite. Replays the player's own recordings (build/port/app_recs)
and one short tape per level (the level tour's stick + attack script from the Level Select state) WINDOWED at the player's settings (Enhanced, 16:9,
Retina 1600x1200 window, MSAA 4, aniso 4, per-pixel + specular, full Look, --fps60), one game at a time, and summarises per tape from the game's own
per-second lines: DISTINCT pictures/s, game clock, in-between pictures done / late / skipped, and the artifact measures of consecutive presented
pictures ([artifacts]: A-B-A = flicker / pops of an in-between against its two real neighbours, out-of-range = smears / ghosts, real-frame A-B-A).
Results: build/port/fps60suite/VARIANT/{TAPE.log, summary.json, summary.md}.
fps60_suite.py compare BEFORE AFTER: tape x measure table with both values; a measure that got worse is marked.
Never runs while a game from the player's app is running (it waits); never touches the player's folders (own card copies, own state folders)."""
import os, sys, re, json, subprocess, time, shutil, struct
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = R + '/build/port/fps60suite'
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
RECS = R + '/build/port/app_recs'; STATES = R + '/build/port/states'
PLAYER_CARD = os.path.expanduser('~/Library/Application Support/Tak2 Port/card')
SETTINGS = ['--msaa', '4', '--aniso', '4', '--lighting', 'pixel', '--specular', '--look', 'ssao=0.60,bloom=0.40,grade=natural:0.60,sharpen=0.30', '--fps60', '--aspect', '16:9']
WINDOW = '2133x1200'   # the 1600x1200 launcher window at 16:9 (same height); Retina: twice that in pixels
def rec(name): return RECS + '/tak2_2026-10-12_%s.t2rec' % name
# slots the player's sessions started from, regenerated from the tape that saved them (offscreen, into the suite's own folder)
SLOTS = {'app_test_1701': (rec('17-34-04'), 'boot', 1701 + 30), 'village_3905': (rec('12-14-33'), 'L_PLNTRM1A', 3905 + 30)}
USER = [  # name, tape, start ('boot' | 'L_<LEVEL>' | 'slot:<SLOTS key>'), first and last frame of the tape
    ('wetstone_1714', rec('17-14-54'), 'boot', 1, 7954), ('session_2050', rec('20-50-38'), 'boot', 1, 7028),
    ('session_2048a', rec('20-48-16'), 'slot:app_test_1701', 1701, 2728), ('session_2048b', rec('20-48-41'), 'slot:app_test_1701', 1701, 3736),
    ('session_2112', rec('21-12-24'), 'slot:app_test_1701', 1701, 2016), ('dream11_long_1216', rec('12-16-53'), 'L_ST1D1', 3300, 12790),
    ('dream11_1202', rec('12-02-56'), 'L_ST1D1', 3300, 5862), ('dream11_1208', rec('12-08-08'), 'L_ST1D1', 3300, 4645),
    ('village_1214', rec('12-14-33'), 'L_PLNTRM1A', 3300, 4293), ('village_1339', rec('13-39-50'), 'slot:village_3905', 3905, 6681),
    ('fortress_1214', rec('12-14-53'), 'L_DRMFORT', 3300, 3719)]
LEVELS = 'ST1D1,ST1D2,ST1D3,ST1N2,ST1N3,ST1N4,ST1RR1,ST1RR2,ST2MJINT,ST2RAA,ST2RAB,ST2RR3,ST2RWA,ST2RWB,ST2RWC,DRMFORT,DRMTWR,PLNTRM1A,PLNTRM1B,FINAL'.split(',')
TOUR_MOVES = ['2800:SUP:360', '3200:SRIGHT:150', '3400:SUP:420', '3850:B:4', '3950:B:4', '4050:SLEFT:150', '4250:SUP:480']   # level_tour.py's first 25 s
def tour_presses(): return sum((['--press', '%d:%s' % (int(m.split(':')[0]) - 2800 + 3360, m.split(':', 1)[1])] for m in TOUR_MOVES), [])
# cases: frame windows of a tape (summarised from that tape's log; no extra runs), matching the moments of the player's 22:23 screen recording
# (build/port/app_recs/rec2223): name, tape, first frame, last frame, what it shows
CASES = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fps60_cases.json'))) if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fps60_cases.json')) else []
TAPES = [(n, t, s, a, b, []) for n, t, s, a, b in USER] + [('tour_' + L, None, 'L_' + L, 3300, 4900, tour_presses()) for L in LEVELS]

def player_game_running():
    return subprocess.run(['pgrep', '-f', 'Tak 2.app/Contents/Resources/tak2'], capture_output=True).returncode == 0
def wait_quiet():
    shown = False
    while player_game_running():
        if not shown: print(time.strftime('[%H:%M:%S]'), 'a game from the player\'s app is running: waiting', flush=True); shown = True
        time.sleep(20)
def card_copy(d):
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(PLAYER_CARD): subprocess.run(['cp', '-c', os.path.join(PLAYER_CARD, f), os.path.join(d, f)], check=True)
def base_cmd(B, card):
    return [B + '/tak2', '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', B + '/env', '--iso', ISO, '--fmv', '--card', '--card-dir', card, '--overrides']
def base_env(B, states):
    e = dict(os.environ); e.update({'TAK2_STATE_DIR': states, 'TAK2_FFMPEG': B + '/ffmpeg', 'TAK2_ENABLED_LIST': B + '/runtime/overrides_enabled.txt',
                                    'TAK2_WINDOW_SIZE': WINDOW, 'TAK2_AUDIO_MUTE': '1'}); return e
def start_args(start, slots_dir):
    if start == 'boot': return []
    if start.startswith('L_'): return ['--load-state', STATES + '/' + start + '.t2state']
    return ['--load-state', slots_dir + '/' + start[5:] + '/slot1.t2s']

def regen_slots(B):
    d = OUT + '/slots'
    for k, (tape, start, until) in SLOTS.items():
        sd = d + '/' + k
        if os.path.exists(sd + '/slot1.t2s'): continue
        shutil.rmtree(sd, ignore_errors=True); os.makedirs(sd); card_copy(sd + '/card')
        cmd = base_cmd(B, sd + '/card') + start_args(start, d) + ['--replay', tape, '--frames', str(until)]
        print(time.strftime('[%H:%M:%S]'), 'regenerating slot', k, flush=True)
        with open(sd + '/regen.log', 'w') as lf: subprocess.run(cmd, env=base_env(B, sd), cwd=B, stdout=lf, stderr=subprocess.STDOUT, timeout=900)
        if not os.path.exists(sd + '/slot1.t2s'): sys.exit('slot %s not regenerated (see %s/regen.log)' % (k, sd))

def parse(log, f0=None, f1=None):
    secs = []; cur = {}
    for l in open(log, errors='replace'):
        m = re.match(r'\[present\] f(\d+) DISTINCT pictures ([0-9.]+)/s .*?game clock ([0-9.]+)x, new frames ([0-9.]+)/s', l)
        if m: cur = {'f': int(m.group(1)), 'distinct': float(m.group(2)), 'clock': float(m.group(3)), 'new': float(m.group(4))}; secs.append(cur); continue
        m = re.match(r'\[interp\] f(\d+) .*?late \(no in-between, game speed kept\) (\d+); in-between pictures (\d+), skipped (\d+)', l)
        if m and secs:
            secs[-1].update({'late': int(m.group(2)), 'done': int(m.group(3)), 'skipped': int(m.group(4))})
            j = re.search(r'camera vs the view: (\d+) ticks, off by ([0-9.]+) deg \(max ([0-9.]+)\) ([0-9.]+) units \(max ([0-9.]+)\)', l)
            if j: secs[-1].update(dict(zip(['jn', 'jdeg', 'jdegmax', 'junit', 'junitmax'], [float(x) for x in j.groups()])))
            continue
        m = re.match(r'\[artifacts\] f\d+ in-between judged (\d+): A-B-A mean ([0-9.]+)% max ([0-9.]+)%, out-of-range mean ([0-9.]+)% max ([0-9.]+)%(?:, area flicker mean ([0-9.]+)% max ([0-9.]+)%)?; real judged (\d+): A-B-A mean ([0-9.]+)% max ([0-9.]+)%; gaps (\d+)', l)
        if m and secs: secs[-1].update(dict(zip(['bj', 'aba', 'abamax', 'out', 'outmax', 'area', 'areamax', 'rj', 'raba', 'rabamax', 'gaps'], [float(x or 0) for x in m.groups()])))
    # seconds of play: game frames coming at ~30/s and the 60 fps path active (in-between pictures done, late or skipped; not black boot screens,
    # movies, the pause menu or the hidden frames after a load); the first such second is the start
    play = [s for s in secs if s.get('new', 0) >= 25 and s.get('done', 0) + s.get('late', 0) + s.get('skipped', 0) + s.get('bj', 0) > 0][1:]   # bj: in-betweens judged (independent of the counters)
    if f0 is not None: play = [s for s in secs if f0 <= s['f'] <= f1 + 60 and 'done' in s]
    def wmean(k, w): t = sum(s.get(w, 0) for s in play); return sum(s.get(k, 0) * s.get(w, 0) for s in play) / t if t else 0.0
    ticks = sum(s['done'] + s['late'] + s['skipped'] for s in play)
    r = {'seconds': len(play), 'distinct_mean': sum(s['distinct'] for s in play) / len(play) if play else 0, 'distinct_min': min((s['distinct'] for s in play), default=0),
         'clock_mean': sum(s['clock'] for s in play) / len(play) if play else 0, 'clock_min': min((s['clock'] for s in play), default=0),
         'inbetween_pct': 100.0 * sum(s['done'] for s in play) / ticks if ticks else 0, 'late': sum(s['late'] for s in play), 'skipped': sum(s['skipped'] for s in play),
         'aba': wmean('aba', 'bj'), 'aba_max': max((s.get('abamax', 0) for s in play), default=0), 'out': wmean('out', 'bj'), 'out_max': max((s.get('outmax', 0) for s in play), default=0),
         'jitter_deg': wmean('jdeg', 'jn'), 'jitter_deg_max': max((s.get('jdegmax', 0) for s in play), default=0), 'jitter_units': wmean('junit', 'jn'),
         'area': wmean('area', 'bj'), 'area_max': max((s.get('areamax', 0) for s in play), default=0),
         'real_aba': wmean('raba', 'rj'), 'real_aba_max': max((s.get('rabamax', 0) for s in play), default=0), 'judged': int(sum(s.get('bj', 0) for s in play)), 'gaps': int(sum(s.get('gaps', 0) for s in play))}
    return r

COLS = [('distinct_mean', 'fps', '%.1f', +1), ('distinct_min', 'fps min', '%.1f', +1), ('clock_min', 'speed min', '%.2f', +1), ('inbetween_pct', 'in-between %', '%.1f', +1),
        ('jitter_deg', 'jitter deg', '%.3f', -1), ('jitter_deg_max', 'jitter max', '%.2f', -1), ('aba', 'flicker %', '%.4f', -1), ('area', 'area flicker %', '%.4f', -1), ('area_max', 'area max', '%.3f', -1), ('aba_max', 'flicker max', '%.3f', -1), ('out', 'smear %', '%.4f', -1), ('out_max', 'smear max', '%.3f', -1), ('real_aba', 'real A-B-A %', '%.4f', -1)]
def table(res):
    for r in res.values():
        for k in ('jitter_deg', 'jitter_deg_max', 'jitter_units', 'area', 'area_max'): r.setdefault(k, 0.0)
    o = ['| tape | s | ' + ' | '.join(c[1] for c in COLS) + ' |', '|' + '---|' * (len(COLS) + 2)]
    for n, r in res.items(): o.append('| %s | %d | ' % (n, r['seconds']) + ' | '.join(c[2] % r[c[0]] for c in COLS) + ' |')
    return '\n'.join(o)

def run(variant, B, only, extra_env):
    vd = OUT + '/' + variant; os.makedirs(vd, exist_ok=True); regen_slots(B); res = {}
    sp = vd + '/summary.json'
    if os.path.exists(sp): res = json.load(open(sp))
    for name, tape, start, f0, f1, presses in TAPES:
        if only and name not in only: continue
        wait_quiet()
        td = vd + '/run_' + name; shutil.rmtree(td, ignore_errors=True); os.makedirs(td); card_copy(td + '/card')
        cmd = base_cmd(B, td + '/card') + ['--window'] + SETTINGS + start_args(start, OUT + '/slots') + (['--replay', tape] if tape else []) + presses + ['--frames', str(f1 + 30)]
        env = base_env(B, td + '/states'); os.makedirs(td + '/states'); env.update(extra_env)
        t0 = time.time(); print(time.strftime('[%H:%M:%S]'), variant, name, '(%d s of game)' % ((f1 - f0) / 60), flush=True)
        with open(vd + '/' + name + '.log', 'w') as lf:
            try: subprocess.run(cmd, env=env, cwd=B, stdout=lf, stderr=subprocess.STDOUT, timeout=(f1 - f0) / 60 * 2 + 240)
            except subprocess.TimeoutExpired: print('   timeout', flush=True)
        shutil.rmtree(td, ignore_errors=True)
        res[name] = parse(vd + '/' + name + '.log'); r = res[name]
        for c in CASES:
            if c['tape'] == name: res['case: ' + c['name']] = parse(vd + '/' + name + '.log', c['f0'], c['f1'])
        print('   %.0f s: fps %.1f (min %.1f), speed min %.2f, in-between %.1f %%, flicker %.4f %% (max %.3f), smear %.4f %%' % (time.time() - t0, r['distinct_mean'], r['distinct_min'], r['clock_min'], r['inbetween_pct'], r['aba'], r['aba_max'], r['out']), flush=True)
        json.dump(res, open(sp, 'w'), indent=1)
    open(vd + '/summary.md', 'w').write(table(res) + '\n'); print(table(res))

def compare(a, b):
    A = json.load(open(OUT + '/' + a + '/summary.json')); Bv = json.load(open(OUT + '/' + b + '/summary.json'))
    o = ['| tape | ' + ' | '.join(c[1] for c in COLS) + ' |', '|' + '---|' * (len(COLS) + 1)]; worse = []
    for n in A:
        if n not in Bv: continue
        for k in ('jitter_deg', 'jitter_deg_max', 'jitter_units', 'area', 'area_max'): A[n].setdefault(k, 0.0); Bv[n].setdefault(k, 0.0)
        cells = []
        for k, lbl, fmt, good in COLS:
            x, y = A[n][k], Bv[n][k]; tol = 0.5 if 'distinct' in k or k == 'inbetween_pct' else 0.02 if k.startswith('clock') else 0.002 + 0.1 * abs(x)
            bad = (y - x) * good < -tol; cells.append((fmt % x) + ' -> ' + (fmt % y) + (' **worse**' if bad else ''))
            if bad: worse.append('%s %s' % (n, lbl))
        o.append('| %s | ' % n + ' | '.join(cells) + ' |')
    print('\n'.join(o)); print('\nworse: %s' % (', '.join(worse) if worse else 'none'))

if __name__ == '__main__':
    a = sys.argv[1:]
    if a and a[0] == 'compare': compare(a[1], a[2]); sys.exit(0)
    if a and a[0] == 'summarize':   # re-parse a variant's logs (after a change to parse)
        vd = OUT + '/' + a[1]; res = {n: parse(vd + '/' + n + '.log') for n, *_ in TAPES if os.path.exists(vd + '/' + n + '.log')}
        for c in CASES:
            if os.path.exists(vd + '/' + c['tape'] + '.log'): res['case: ' + c['name']] = parse(vd + '/' + c['tape'] + '.log', c['f0'], c['f1'])
        json.dump(res, open(vd + '/summary.json', 'w'), indent=1); open(vd + '/summary.md', 'w').write(table(res) + '\n'); print(table(res)); sys.exit(0)
    if not a or a[0] != 'run': sys.exit(__doc__)
    variant = a[1]; B = R + '/build/port/aot_app25'; only = set(); env = {}
    i = 2
    while i < len(a):
        if a[i] == '--bin': B = os.path.abspath(a[i + 1]); i += 2
        elif a[i] == '--tapes': only = set(a[i + 1].split(',')); i += 2
        elif a[i] == '--env': k, v = a[i + 1].split('=', 1); env[k] = v; i += 2
        else: sys.exit('unknown argument ' + a[i])
    run(variant, B, only, env)
