#!/usr/bin/env python3
# level_tour.py [--bin DIR] [--jobs 2] [--levels A,B,...] [--out DIR]: for every level reachable by --goto-level, an offscreen real-clock run that warps
# into it, moves Tak for 60 s (stick + attacks) and checks: no halt, the level's file opened, Tak moved, a sane picture (varying, not black, no magenta),
# clean audio (ring under/overruns < 10, AX >= 98 % of ticks, audible frames keep coming). One screenshot per level at +30 s.
# Writes docs/port/level_tour.md (pass/fail per level) and docs/port/shots/tour/<LEVEL>.png.
import os, sys, re, json, subprocess, time, shutil, concurrent.futures as cf
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
def opt(name, default=None):
    if name in sys.argv: i = sys.argv.index(name); return sys.argv[i + 1] if i + 1 < len(sys.argv) else default
    return default
BINDIR = opt('--bin', R + '/build/port/stable'); BIN = BINDIR + '/tak2'; ENV_DIR = BINDIR + '/env'
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
JOBS = int(opt('--jobs', '2'))
OUT = os.path.abspath(opt('--out', R + '/build/port/tour2')); os.makedirs(OUT, exist_ok=True)
SHOTS = os.path.abspath(os.environ.get('TOUR_SHOTS', R + '/docs/port/shots/tour')); os.makedirs(SHOTS, exist_ok=True)   # TOUR_SHOTS / TOUR_MD: a candidate's tour (e.g. the whole-game AOT) must not overwrite the stable build's record
OVR = '--overrides' in sys.argv   # run with the folder's runtime/overrides_enabled.txt
LEVELS = (opt('--levels') or 'ST1D1,ST1D2,ST1D3,ST1N2,ST1N3,ST1N4,ST1RR1,ST1RR2,ST2MJINT,ST2RAA,ST2RAB,ST2RR3,ST2RWA,ST2RWB,ST2RWC,DRMFORT,DRMTWR,PLNTRM1A,PLNTRM1B,FINAL').split(',')
WARP = 2400; END = WARP + 3600 + 300
MOVES = ['2800:SUP:360', '3200:SRIGHT:150', '3400:SUP:420', '3850:B:4', '3950:B:4', '4050:SLEFT:150', '4250:SUP:480', '4800:B:4', '4900:SDOWN:200', '5150:SUP:600', '5800:A:4']

def run_level(L):
    d = os.path.join(OUT, L); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--no-fmv', '--card', '--card-dir', d + '/card', '--frames', str(END), '--goto-level', L, str(WARP),
           '--press', '1300:START:4', '--press', '1900:A:4', '--screenshot', SHOTS + '/' + L + '_%d.png', '--shot-frames', str(WARP + 1800)]
    for m in MOVES: cmd += ['--press', m]
    env = dict(os.environ, TAK2_GATELOG='1', TAK2_FRAMEMEAN=d + '/frames.txt', TAK2_PLAY_AUDIO='1', TAK2_AUDIO_CLOCK='1')
    if OVR: cmd = cmd + ['--overrides']; env['TAK2_ENABLED_LIST'] = BINDIR + '/runtime/overrides_enabled.txt'
    t0 = time.time()
    try:
        r = run_own(cmd, cwd=d, env=env, capture_output=True, text=True, timeout=600); out = r.stdout + r.stderr; rc = r.returncode
    except subprocess.TimeoutExpired as e:
        out = 'TIMEOUT'; rc = -999
    open(d + '/log.txt', 'w').write(out)
    res = {}
    res['no_halt'] = (rc == 0 and 'HALT' not in out and 'result:' in out, 'rc %d, %s' % (rc, (re.search(r'^result: .*', out, re.M).group(0)[:60] if re.search(r'^result: .*', out, re.M) else 'no result line')))
    lv = re.search(r'^\[gate\] open f(\d+) ax \d+ %s\.dbu' % re.escape(L), out, re.M | re.I)
    res['loaded'] = (lv is not None, 'level file opened at f%s' % (lv.group(1) if lv else '-'))
    gl = [(int(m.group(1)), float(m.group(2)), float(m.group(3)), float(m.group(4)), int(m.group(5))) for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) .*? ld (\d+)', out, re.M)]
    after = [g for g in gl if g[0] > WARP + 300]
    pos = set((round(g[1]), round(g[3])) for g in after)
    res['moved'] = (len(pos) >= 4, '%d distinct positions after the warp' % len(pos))
    rows = []
    if os.path.exists(d + '/frames.txt'):
        for l in open(d + '/frames.txt'):
            if '|' not in l: continue
            h, rest = l.split('|', 1); h = h.split(); toks = rest.split()
            try: rows.append((int(h[0]), float(h[1]), float(h[2]), float(h[3]), float(h[4]), tuple(int(float(v)) for v in toks[:48])))
            except ValueError: pass
    late = [r_ for r_ in rows if r_[0] > WARP + 300]
    means = [(r_[1] + r_[2] + r_[3]) / 3 for r_ in late]
    distinct = len(set(r_[5] for r_ in late)); mag = max([r_[4] for r_ in late] or [0])
    res['picture'] = (len(late) >= 100 and distinct >= 20 and 5 < (sum(means) / max(len(means), 1)) < 250 and mag < 0.02, '%d frames, %d distinct thumbnails, mean brightness %.0f, max magenta fraction %.3f' % (len(late), distinct, sum(means) / max(len(means), 1), mag))
    ur = re.findall(r'\[audio\] ring: (\d+) underruns, (\d+) overruns', out)
    mm = re.findall(r'DSP command lists processed (\d+) \(ticks (\d+)[,)]', out)
    ax = (int(mm[-1][0]) / max(int(mm[-1][1]), 1)) if mm else 0
    ld = (after[-1][4] - after[0][4]) if len(after) >= 2 else 0
    res['audio'] = (bool(ur) and int(ur[-1][0]) + int(ur[-1][1]) < 10 and ax >= 0.98 and ld >= 200, 'ring under/over %s, AX %.1f%% of ticks, audible frames after the warp +%d' % (ur[-1] if ur else '?', ax * 100, ld))
    shot = SHOTS + '/' + L + '_%d.png' % (WARP + 1800)
    if os.path.exists(shot): os.replace(shot, SHOTS + '/' + L + '.png')
    return L, res, time.time() - t0

def main():
    results = {}
    with cf.ThreadPoolExecutor(JOBS) as ex:
        for L, res, wall in ex.map(run_level, LEVELS):
            results[L] = res; print('%s: %s (%.0f s)' % (L, ' '.join('%s=%s' % (k, 'PASS' if v[0] else 'FAIL') for k, v in res.items()), wall), flush=True)
    json.dump(results, open(OUT + '/results.json', 'w'), indent=1)
    lines = ['# Level tour (%s)' % time.strftime('%Y-%m-%d %H:%M'), '', 'Binary: %s. Each level: warp with --goto-level at frame %d, 60 s of stick movement and attacks, offscreen, real clock, overrides %s, audio through the exact clocked sink.' % (BIN, WARP, 'ON' if OVR else 'off'), '',
             '| level | result | no halt | loaded | moved | picture | audio | shot |', '|---|---|---|---|---|---|---|---|']
    for L in LEVELS:
        res = results.get(L, {}); allok = all(v[0] for v in res.values()) and bool(res)
        cell = lambda k: ('PASS' if res[k][0] else 'FAIL') + ': ' + res[k][1] if k in res else '-'
        lines.append('| %s | %s | %s | %s | %s | %s | %s | %s |' % (L, 'PASS' if allok else 'FAIL', cell('no_halt'), cell('loaded'), cell('moved'), cell('picture'), cell('audio'), ('![%s](shots/tour/%s.png)' % (L, L)) if os.path.exists(SHOTS + '/' + L + '.png') else '-'))
    open(os.environ.get('TOUR_MD', R + '/docs/port/level_tour.md'), 'w').write('\n'.join(lines) + '\n')
    print('levels passed: %d of %d' % (sum(1 for L in LEVELS if results.get(L) and all(v[0] for v in results[L].values())), len(LEVELS)))
main()
