#!/usr/bin/env python3
# make_experimental.py: build/port/experimental/ (same layout as stable: tak2, env, ffmpeg, runtime/) running WITH native overrides: the functions
# verified on a current binary (build/port/experimental_lists/overrides_enabled.txt), minus docs/port/bad_overrides.md and runtime/overrides_disabled.txt.
# Then plays the gate's opening (real clock, human-speed inputs, card on, movies) with overrides on; a halt / hang / no control in the first dream
# world is bisected to the override(s) responsible (delta debugging over the enabled list, runs with TAK2_OVERRIDES_ONLY), those are disabled and the
# run repeats. Writes build/port/experimental/README.md with the measured outcome. One game process at a time.
import os, sys, re, shutil, subprocess, time, json
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
E = os.environ.get('EXP_DIR', R + '/build/port/experimental_work')   # a WORK folder: games run from it during the rounds; build/port/experimental is only ever switched by publish_dir.py   # EXP_DIR: assemble elsewhere (a bisection may be using the published folder)
BIN_SRC = sys.argv[1] if len(sys.argv) > 1 else R + '/build/port/rt/tak2_new'
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
ROUTE = ['1300:START:4', '1900:A:4', '3200:A:4', '3600:A:4']
BOT = '3800:-864.6:15.35:0.3:40;7000:-120:6:0.2:0;14250:0:0:100000:0'
FRAMES = 16500   # the first dream world's cutscene ends between ~f13400 and ~f14500 depending on real-clock audio timing
log = open(R + '/build/port/experimental_build.log', 'a')
def say(*a):
    s = ' '.join(str(x) for x in a); print(s, flush=True); log.write(time.strftime('%H:%M ') + s + '\n'); log.flush()

def assemble(enabled):
    shutil.rmtree(E, ignore_errors=True); os.makedirs(E + '/runtime')
    shutil.copy(BIN_SRC, E + '/tak2'); run_own(['codesign', '-s', '-', '-f', E + '/tak2'], capture_output=True)
    shutil.copytree(R + '/build/port/env', E + '/env')
    shutil.copy(R + '/.venv/lib/python3.14/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1', E + '/ffmpeg'); os.chmod(E + '/ffmpeg', 0o755)
    open(E + '/runtime/overrides_enabled.txt', 'w').write(''.join(a + '\n' for a in sorted(enabled)))
    shutil.copy(R + '/runtime/overrides_disabled.txt', E + '/runtime/overrides_disabled.txt')
    shutil.copy(R + '/docs/port/natives.tsv', E + '/natives.tsv') if os.path.exists(R + '/docs/port/natives.tsv') else None

def run_opening(enabled, tag, only=None, fmv=True, frames=None):
    frames = frames or FRAMES
    d = R + '/build/port/exp_runs/' + os.environ.get('EXP_TAG', '') + tag; shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/runtime'); os.makedirs(d + '/card'); os.makedirs(d + '/docs/port')
    open(d + '/runtime/overrides_enabled.txt', 'w').write(''.join(a + '\n' for a in sorted(enabled)))
    shutil.copy(R + '/runtime/overrides_disabled.txt', d + '/runtime/overrides_disabled.txt')
    if os.path.exists(R + '/docs/port/natives.tsv'): shutil.copy(R + '/docs/port/natives.tsv', d + '/docs/port/natives.tsv')
    cmd = [E + '/tak2', '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', E + '/env', '--iso', ISO, '--fmv' if fmv else '--no-fmv', '--frames', str(frames), '--card', '--card-dir', d + '/card', '--overrides']
    for p in ROUTE: cmd += ['--press', p]
    env = dict(os.environ, TAK2_ANCHOR='MeetsDJ.cut:4462', TAK2_VOIDRET=R + '/build/port', TAK2_GATELOG='1', TAK2_PLAY_AUDIO='1', TAK2_AUDIO_MUTE='1', TAK2_FFMPEG=E + '/ffmpeg', TAK2_BOT=BOT, TAK2_CRASHBT='1', TAK2_MOVIEDBG='1')
    if only is not None: env['TAK2_OVERRIDES_ONLY'] = ' '.join(sorted(only))
    while os.getloadavg()[0] > float(os.environ.get('TAK2_LOAD_FACTOR', '1')) * os.cpu_count():   # the user works on this Mac: back off while the load average is above the core count
        time.sleep(30)
    t0 = time.time(); want = frames
    # progress watchdog: no new frame line for 90 s = a hang (an override looping inside guest code), a hard failure
    lf = open(d + '/run.out', 'w'); pr = popen_own(cmd, cwd=d, env=env, stdout=lf, stderr=subprocess.STDOUT)
    last_f, last_t, hung = -1, time.time(), False
    while pr.poll() is None:
        time.sleep(5)
        try: txt = open(d + '/run.out', errors='replace').read()
        except OSError: txt = ''
        fm = re.findall(r'^\[gate\] f(\d+) ', txt, re.M)
        cur = len(txt)   # any new output is progress (movies print a line every 100 frames with TAK2_MOVIEDBG)
        if cur != last_f: last_f, last_t = cur, time.time()
        elif time.time() - last_t > 90 or time.time() - t0 > 2400: kill_own(pr); hung = True
    lf.close(); out = open(d + '/run.out', errors='replace').read(); rc = pr.returncode
    if hung: lf_ = int(fm[-1]) if fm else 0; out += '\nresult: HALT: HANG (no progress for 90 s at f%d) frames %d\n' % (lf_, lf_); rc = 1
    open(d + '/log.txt', 'w').write(out if isinstance(out, str) else '')
    halt = re.search(r'^result: (HALT.*)$', out, re.M) if isinstance(out, str) else None
    frames = int(re.search(r'^result: .*frames (\d+)', out, re.M).group(1)) if isinstance(out, str) and re.search(r'^result: .*frames (\d+)', out, re.M) else 0
    st = [(int(m.group(1)), float(m.group(2)), float(m.group(4)), int(m.group(5))) for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) .*? cs (\d+)', out if isinstance(out, str) else '', re.M)]
    dream = [s for s in st if s[0] > 5300]
    ctl = next((x[0] for x in st if x[0] >= 13000 and x[3] == 0), None)   # control returned: the cutscene flag cleared in the first dream world
    moved = ctl is not None and len(set((round(x[1]), round(x[2])) for x in st if x[0] >= ctl)) >= 3
    active = re.search(r'host overrides active: (\d+)', out) if isinstance(out, str) else None
    crash = 'signal' in out if isinstance(out, str) else False
    ok = rc == 0 and not halt and frames >= FRAMES - 50 and moved
    hard_fail = bool(halt) or crash or out == 'TIMEOUT' or frames < want - 50   # what the bisection chases (control-return timing is not an override failure)
    _bt = out[out.find('*** signal'):] if isinstance(out, str) and '*** signal' in out else ''   # innermost native frame of the backtrace; the invoke bridge counts (an inlined body crashes there)
    named = re.findall(r'(?:host_fn_|gm_invoke_fn_)([0-9A-F]{8})', _bt) if crash else []
    voidret = sorted(set(re.findall(r'^\[voidret\] fn_([0-9A-F]{8}) declared void', out, re.M))) if isinstance(out, str) else []
    return dict(voidret=voidret, named=named[:1], hard_fail=hard_fail, ok=ok, rc=rc, frames=frames, halt=halt.group(1) if halt else ('crash (signal)' if crash else ('TIMEOUT' if out == 'TIMEOUT' else '')), moved=moved,
                active=int(active.group(1)) if active else 0, wall=time.time() - t0, dir=d)

DD_FRAMES = [None]   # a bisection step runs a little past the failure it chases
def ddmin(cands):
    # smallest subset of cands that still fails the opening (with every other candidate off)
    n = 2; c = sorted(cands); it = 0
    while len(c) >= 2:
        chunks = [c[i * len(c) // n:(i + 1) * len(c) // n] for i in range(n)]; reduced = False
        for i, ch in enumerate(chunks):
            it += 1; r = run_opening(ch, 'dd%d' % it, only=ch, fmv=False, frames=DD_FRAMES[0]); say('  ddmin: chunk %d/%d (%d) -> %s' % (i + 1, n, len(ch), 'FAIL ' + r['halt'] if r['hard_fail'] else 'ok'))
            if r['hard_fail'] and r['named']: return r['named']   # a crash inside a named host function: that is the culprit
            if r['hard_fail']: c = ch; n = 2; reduced = True; break
        if not reduced:
            for i, ch in enumerate(chunks):
                rest = [x for x in c if x not in ch]
                it += 1; r = run_opening(rest, 'dd%d' % it, only=rest, fmv=False, frames=DD_FRAMES[0]); say('  ddmin: complement %d/%d (%d) -> %s' % (i + 1, n, len(rest), 'FAIL ' + r['halt'] if r['hard_fail'] else 'ok'))
                if r['hard_fail'] and r['named']: return r['named']
                if r['hard_fail']: c = rest; n = max(n - 1, 2); reduced = True; break
        if not reduced:
            if n >= len(c): break
            n = min(len(c), 2 * n)
    return c

def main():
    enabled = set(l.strip() for l in open(R + '/build/port/experimental_lists/overrides_enabled.txt') if l.strip())
    bad = set(a.upper() for l in re.findall(r'(?m)^- ([^:\n]*)', open(R + '/docs/port/bad_overrides.md').read()) for a in re.findall(r'\b([0-9A-Fa-f]{8})\b', l))   # every address before the ':' of a top-level entry (pairs too)
    dis = set(l.split()[0].upper() for l in open(R + '/runtime/overrides_disabled.txt') if l.strip() and not l.startswith('#'))
    enabled -= bad | dis
    prev = R + '/build/port/experimental_lists/disabled_by_bisection.txt'
    if os.path.exists(prev): enabled -= set(l.strip() for l in open(prev) if l.strip())
    say('experimental: %d enabled after removing bad_overrides/disabled' % len(enabled))
    assemble(enabled)
    disabled_now = []
    for rnd in range(1, int(os.environ.get("EXP_ROUNDS", "30"))):
        r = run_opening(enabled, 'round%d' % rnd)
        say('round %d: %s (frames %d, halt %s, control in the first dream world %s, %d overrides active, %.0f s)' % (rnd, 'PASS' if r['ok'] else 'FAIL', r['frames'], r['halt'] or '-', r['moved'], r['active'], r['wall']))
        if r['voidret'] and [x for x in r['voidret'] if x in enabled]:   # void native overrides whose result the game reads (TAK2_VOIDRET): wrong by construction, no bisection needed
            say('round %d: void overrides whose result is read: %s' % (rnd, ' '.join(r['voidret'])))
            culprit = [x for x in r['voidret'] if x in enabled]
            disabled_now += culprit; enabled -= set(culprit)
            open(R + '/build/port/experimental_lists/disabled_by_bisection.txt', 'a').write(''.join(c + '\n' for c in culprit))
            with open(R + '/docs/port/bad_overrides.md', 'a') as bo:
                for c in culprit: bo.write('- %s: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, %s)\n' % (c, time.strftime('%Y-%m-%d')))
            assemble(enabled); continue
        if r['ok']:   # the opening passes offscreen: now the windowed check (presented frames, real clock, flicker ON vs OFF) before calling it a pass
            lst = R + '/build/port/exp_runs/windowed_enabled.txt'; open(lst, 'w').write(''.join(x + '\n' for x in sorted(enabled)))
            w = run_own([sys.executable, R + '/tools/port/ov_compare.py', E + '/tak2', '--windowed', '--frames', '3000', '--enabled', lst, '--out', R + '/build/port/exp_runs/windowed'], capture_output=True, text=True)
            line = (re.findall(r'^WINDOWED .*$', w.stdout, re.M) or ['WINDOWED FAIL: no result'])[-1]
            say('round %d: %s' % (rnd, line)); r['windowed'] = line
            if 'WINDOWED PASS' not in line: r['ok'] = False; say('round %d: NOT a pass: the build flickers in a window (not published as passing)' % rnd); break
            break
        if not r['hard_fail']:   # no halt/crash, only control did not come back in time: run once more before bisecting
            say('round %d: no halt or crash; repeating (control-return timing)' % rnd); continue
        DD_FRAMES[0] = min(FRAMES, max(r['frames'], 600) + 1500)
        culprit = r['named'] if r['named'] else ddmin(enabled)   # a crash backtrace naming a host function is the culprit itself
        say('culprit(s): %s' % ' '.join(culprit)); disabled_now += culprit; enabled -= set(culprit)
        open(R + '/build/port/experimental_lists/disabled_by_bisection.txt', 'a').write(''.join(c + '\n' for c in culprit))
        assemble(enabled)
    json.dump(dict(enabled=len(enabled), disabled=disabled_now, last=r), open(R + '/build/port/experimental_build.json', 'w'), indent=1)
    if r.get('ok') and not os.environ.get('EXP_NOPUBLISH'):   # EXP_NOPUBLISH=1: the caller runs the full gate first and publishes itself. Passing (offscreen opening + windowed flicker check): README into the work folder, then publish without touching a running copy
        run_own([sys.executable, R + '/tools/port/experimental_readme.py'], env=dict(os.environ, EXP_DIR=E))
        pub = run_own([sys.executable, R + '/tools/port/publish_dir.py', E, R + '/build/port/experimental'], capture_output=True, text=True)
        say((pub.stdout or pub.stderr).strip().split('\n')[0])
    return enabled, disabled_now, r

if __name__ == '__main__':
    main()
