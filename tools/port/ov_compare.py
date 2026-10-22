#!/usr/bin/env python3
# ov_compare.py BIN [--tape T] [--frames N] [--every K] [--enabled LIST] [--out DIR] [--bisect]
# Overrides ON vs OFF on the SAME input: replays a tape (deterministic: --replay + --hash-every turn the audio wall clock off) twice, once with
# the interpreter only and once with the native overrides in LIST, and compares per frame:
#   ram/aram  hashes of guest RAM / ARAM (TAK2_HASH_NOSTACK: thread stacks and the scratch ring are dead bytes, not game state)
#   position  Tak's position ([gate] lines, every 6 frames), cutscene flag
#   level     level files opened ([gate] open), and the frame they open at
#   picture   48-cell frame means of the presented picture (mean abs diff > PIC_TOL)
#   audio     audio ticks / loudness counters ([gate] ax / ld) and the ARAM hash
# Reports the first divergence per channel and overall, then reruns ON with TAK2_OVLOG over the window between the last equal hash and the
# first different one: the overrides that ran there. --bisect narrows that set to the override(s) that cause the divergence (each step runs
# only up to the divergence frame with TAK2_OVERRIDES_ONLY).
import os, sys, re, subprocess, json, time, hashlib, shutil
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__))); from procutil import run_own, popen_own, kill_own   # own children only: never kill by name
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ISO = os.environ.get('TAK2_ISO', os.path.join(R, 'orig/G2FE78/game.iso'))
PIC_TOL = float(os.environ.get('PIC_TOL', '1.0')); PIC_SLACK = int(os.environ.get('PIC_SLACK', '2')); PIC_FROM = int(os.environ.get('PIC_FROM', '30'))   # before the first logo the boot shows a one-frame flash at a varying frame (identical RAM, different picture)
def arg(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default
BIN = os.path.abspath(sys.argv[1])
TAPE = os.path.abspath(arg('--tape', R + '/docs/port/tapes/session_run1.t2rec'))
FRAMES = int(arg('--frames', '6000')); EVERY = int(arg('--every', '6'))
STATE = os.path.abspath(arg('--state')) if arg('--state') else None
CARD_FROM = os.path.abspath(arg('--card-from')) if arg('--card-from') else None   # start from a level state (level_reach.py); the tape must be recorded from the same state
ENABLED = arg('--enabled', R + '/build/port/experimental/runtime/overrides_enabled.txt')
OUT = os.path.abspath(arg('--out', R + '/build/port/ov_compare'))
os.makedirs(OUT, exist_ok=True)
ENV_DIR = os.path.join(os.path.dirname(BIN), 'env') if os.path.isdir(os.path.join(os.path.dirname(BIN), 'env')) else R + '/build/port/env'

def wait_load():
    while os.getloadavg()[0] > float(os.environ.get('TAK2_LOAD_FACTOR', '1')) * os.cpu_count(): time.sleep(30)   # TAK2_LOAD_FACTOR: 1 while the user works on the Mac, higher at night   # the user works on this Mac

def run(tag, on, frames, only=None, ovlog=None, enabled=None):
    d = OUT + '/' + tag; os.makedirs(d + '/runtime', exist_ok=True)
    shutil.rmtree(d + '/card', ignore_errors=True)
    if CARD_FROM: shutil.copytree(CARD_FROM, d + '/card')   # every run starts from the same card (a scenario with a save on it)
    else: os.makedirs(d + '/card', exist_ok=True)
    en = sorted(enabled) if enabled is not None else [l.strip() for l in open(ENABLED) if l.strip()]
    open(d + '/runtime/overrides_enabled.txt', 'w').write(''.join(a + '\n' for a in en))
    open(d + '/runtime/overrides_disabled.txt', 'w').write('')
    # AOT lockstep mode (OVC_AOT=1, 2026-10-11): the "OFF" side is the pure interpreter (--no-aot), the "ON" side the same or OVC_ON_BIN binary with its
    # AOT and WITHOUT overrides (OVC_AOT_OVERRIDES=1 keeps --overrides on both sides); RAM is judged too (AOT runs the interpreter's own semantics)
    aot = bool(os.environ.get('OVC_AOT')); bin_ = (os.environ.get('OVC_ON_BIN') or BIN) if (aot and on) else BIN
    ovr = (['--overrides'] if os.environ.get('OVC_AOT_OVERRIDES') else []) if aot else (['--overrides'] if on else [])
    cmd = [bin_, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO, '--replay', TAPE, '--frames', str(frames),
           '--hash-every', str(EVERY), '--card', '--card-dir', d + '/card', '--no-fmv'] + ovr + (['--no-aot'] if aot and not on else []) + (['--load-state', STATE] if STATE else [])
    env = dict(os.environ, TAK2_VOIDRET=R + '/build/port', TAK2_GATELOG='1', TAK2_HASH_NOSTACK='1', TAK2_QUERY_CLOCK='1', TAK2_FRAMEMEAN=d + '/frames.txt', TAK2_AUDIO_MUTE='1', TAK2_PLAY_AUDIO='1', TAK2_CRASHBT='1')
    if os.path.exists(d + '/frames.txt'): os.remove(d + '/frames.txt')
    if only is not None: env['TAK2_OVERRIDES_ONLY'] = ' '.join(sorted(only))
    if ovlog: env['TAK2_OVLOG'] = '%d:%d' % ovlog
    wait_load()
    try: p = run_own(cmd, cwd=d, env=env, capture_output=True, text=True, timeout=3600); out = p.stdout + p.stderr
    except subprocess.TimeoutExpired: out = 'TIMEOUT'
    open(d + '/log.txt', 'w').write(out)
    return parse(out, d + '/frames.txt')

def parse(out, ff):
    s = dict(hash={}, pos={}, opens=[], audio={}, pic={}, result='', active=0)
    for m in re.finditer(r'^\[hash\] f(\d+) ram=(\w+) aram=(\w+)', out, re.M): s['hash'][int(m.group(1))] = (m.group(2), m.group(3))
    for m in re.finditer(r'^\[gate\] f(\d+) tak (\S+) (\S+) (\S+) hint \S+ \S+ ax (\d+) cs (\d+) .*? ld (\d+)', out, re.M):
        f = int(m.group(1)); s['pos'][f] = (m.group(2), m.group(3), m.group(4), m.group(6)); s['audio'][f] = (m.group(5), m.group(7))
    s['opens'] = [(int(m.group(1)), m.group(2)) for m in re.finditer(r'^\[gate\] open f(\d+) ax \d+ (\S+)', out, re.M)]
    m = re.search(r'^\[state\] loaded .*: frame (\d+)', out, re.M); s['state_f'] = int(m.group(1)) if m else 0
    if os.path.exists(ff):
        for l in open(ff):
            if '|' not in l: continue
            h, rest = l.split('|', 1)
            try: s['pic'].setdefault(int(h.split()[0]), [float(x) for x in rest.split()[:48]])
            except ValueError: pass
    m = re.search(r'^result: (.*)$', out, re.M); s['result'] = m.group(1) if m else ('TIMEOUT' if out == 'TIMEOUT' else 'no result line')
    m = re.search(r'host overrides active: (\d+)', out); s['active'] = int(m.group(1)) if m else 0
    s['voidret'] = re.findall(r'^\[voidret\] (fn_[0-9A-F]{8} declared void.*)$', out, re.M)
    return s

def norm(s):   # a baseline read back from JSON has lists where a fresh parse has tuples
    t = dict(s); t['pos'] = {f: tuple(v) for f, v in s['pos'].items()}; t['audio'] = {f: tuple(v) for f, v in s['audio'].items()}
    t['hash'] = {f: tuple(v) for f, v in s['hash'].items()}; t['opens'] = [tuple(x) for x in s['opens']]; t.setdefault('state_f', 0); return t

def first_div(a, b):
    """first divergence per channel: (frame, detail) or None"""
    r = {}
    def walk(name, da, db, eq, show):
        for f in sorted(set(da) & set(db)):
            if not eq(da[f], db[f]): r[name] = (f, show(da[f], db[f])); return
    a = norm(a); b = norm(b)
    end = min(max(list(a['hash']) + list(a['pos']) + list(a['pic']) + [0]), max(list(b['hash']) + list(b['pos']) + list(b['pic']) + [0]))   # frames both runs covered
    a['opens'] = [o for o in a['opens'] if o[0] <= end]; b['opens'] = [o for o in b['opens'] if o[0] <= end]
    walk('ram', {f: v[0] for f, v in a['hash'].items()}, {f: v[0] for f, v in b['hash'].items()}, lambda x, y: x == y, lambda x, y: '%s vs %s' % (x, y))
    walk('aram', {f: v[1] for f, v in a['hash'].items()}, {f: v[1] for f, v in b['hash'].items()}, lambda x, y: x == y, lambda x, y: '%s vs %s' % (x, y))
    walk('position', a['pos'], b['pos'], lambda x, y: x == y, lambda x, y: 'tak %s cs %s vs tak %s cs %s' % (' '.join(x[:3]), x[3], ' '.join(y[:3]), y[3]))
    walk('audio', a['audio'], b['audio'], lambda x, y: x == y, lambda x, y: 'ax/ld %s vs %s' % ('/'.join(x), '/'.join(y)))
    # pictures: which frame number a presented picture is captured under varies by a frame or two between identical runs (presentation is
    # asynchronous; seen at the first non-black boot frame), so a frame matches when the other run has a picture within +-PIC_SLACK frames
    # within tolerance, in both directions
    def pd(x, y): return sum(abs(p - q) for p, q in zip(x, y)) / len(x)
    for f in sorted(set(a['pic']) | set(b['pic'])):
        if f < PIC_FROM or f > end or f < max(a.get('state_f', 0), b.get('state_f', 0)) + 20: continue   # the first frames after a state load redraw the game's frame-feedback copies (the runtime hides 15 of them in play)
        bad = None
        for src, oth in ((a['pic'], b['pic']), (b['pic'], a['pic'])):
            if f not in src: continue
            near = [oth[g] for g in range(f - PIC_SLACK, f + PIC_SLACK + 1) if g in oth]
            if near and min(pd(src[f], y) for y in near) > PIC_TOL: bad = min(pd(src[f], y) for y in near)
        if bad is not None:
            # a single presented frame that differs while the frames on both sides match the other run: a presentation flash (an older picture shown
            # for one frame in a fade; seen in OFF vs OFF at the first boot frame with identical RAM), reported but not judged
            def near_ok(src, oth, g): return g in src and any(h in oth and pd(src[g], oth[h]) <= PIC_TOL for h in range(g - PIC_SLACK, g + PIC_SLACK + 1))
            fa = [g for g in sorted(a['pic']) if g > f][:2]; fb = [g for g in sorted(a['pic']) if g < f][-2:]
            if len(fa) == 2 and len(fb) == 2 and all(near_ok(a['pic'], b['pic'], g) for g in fa + fb):
                r.setdefault('flash', (f, 'one-frame picture flash (diff %.1f), the frames around it match' % bad)); continue
            r['picture'] = (f, 'mean abs diff %.2f to the nearest picture within +-%d frames (tolerance %.1f)' % (bad, PIC_SLACK, PIC_TOL)); break
    for i, (x, y) in enumerate(zip(a['opens'], b['opens'])):
        if x != y: r['level'] = (min(x[0], y[0]), '%s at f%d vs %s at f%d' % (x[1], x[0], y[1], y[0])); break
    else:
        if len(a['opens']) != len(b['opens']):
            n = min(len(a['opens']), len(b['opens'])); extra = (a['opens'] + b['opens'])[n:] if len(a['opens']) > n else b['opens'][n:]
            l = (a['opens'] if len(a['opens']) > n else b['opens'])[n]
            r['level'] = (l[0], '%s at f%d opened only %s' % (l[1], l[0], 'with overrides OFF' if len(a['opens']) > n else 'with overrides ON'))
    return r

def cache_key():
    st = os.stat(BIN); return hashlib.sha1(('qclock %s %s %d %d %s %d %d%s' % (STATE, BIN, st.st_mtime, st.st_size, TAPE, FRAMES, EVERY, ' interp-noaot' if os.environ.get('OVC_AOT') else '')).encode()).hexdigest()[:12]   # the AOT lockstep baseline (--no-aot) is a different run

GAME = ('position', 'level', 'picture', 'audio', 'aram', 'run') + (('ram',) if os.environ.get('OVC_AOT') else ())   # what the player sees/hears: the gate verdict. RAM is reported, not judged (see ram_report)

def fn_of(pc, _c={}):
    """the function containing a guest pc (symbols.txt .text entries)"""
    if not _c:
        fs = []
        for l in open(R + '/config/G2FE78/symbols.txt'):
            m = re.match(r'^(\S+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)', l)
            if m: fs.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
        _c['fs'] = sorted(fs)
    for a, n, name in _c['fs']:
        if a <= pc < a + n: return name
    return '?'

def ram_report(every, frames):
    """RAM at checkpoints (OFF vs ON): regions that differ, and the ORIGINAL code that writes the first byte of each new region (OFF run with a
    write watch; native code writes memory directly, so only the original's writer is visible). Differences are expected where native code
    leaves different dead bytes (struct padding, freed heap); this lists them so a reader can tell those from live state."""
    import numpy as np
    dd = OUT + '/ramdumps'; os.makedirs(dd + '/off', exist_ok=True); os.makedirs(dd + '/on', exist_ok=True)
    for tag, on in (('off', False), ('on', True)):
        os.environ['TAK2_RAMDUMP_EVERY'] = '%d:%s/%s' % (every, dd, tag); run('ram_' + tag, on, frames); del os.environ['TAK2_RAMDUMP_EVERY']
    out = []; known = []
    for f in range(every, frames + 1, every):
        pa, pb = '%s/off/f%d.bin' % (dd, f), '%s/on/f%d.bin' % (dd, f)
        if not (os.path.exists(pa) and os.path.exists(pb)): continue
        a = np.fromfile(pa, dtype=np.uint8); b = np.fromfile(pb, dtype=np.uint8); d = np.nonzero(a != b)[0]
        regs = []
        for i in d:
            if regs and i - regs[-1][1] <= 64: regs[-1][1] = i; regs[-1][2] += 1
            else: regs.append([int(i), int(i), 1])
        new = [r for r in regs if not any(k[0] - 64 <= r[0] <= k[1] + 64 for k in known)]
        for r in new:
            if len(known) < 40: known.append(r[:2])
        out.append(dict(frame=f, bytes=int(len(d)), regions=len(regs), new=[('%08X' % (0x7E000000 + r[0]), r[1] - r[0] + 1, r[2]) for r in new[:12]]))
        os.remove(pa); os.remove(pb)
    # writers of the first new regions (OFF, watch the first differing byte, last write before the checkpoint)
    seen = 0
    for c in out:
        for i, (adr, span, n) in enumerate(c['new']):
            if seen >= 6: break
            seen += 1; a = int(adr, 16)
            os.environ['TAK2_WATCH'] = '%08X-%08X' % (a & ~3, (a & ~3) + 4); run('ram_watch', False, c['frame']); del os.environ['TAK2_WATCH']
            ws = re.findall(r'^\[watch\] write \S+ size \d+ val (\S+) pc (\S+)', open(OUT + '/ram_watch/log.txt').read(), re.M)
            c['new'][i] = (adr, span, n, ('%s (pc %s, %d writes)' % (fn_of(int(ws[-1][1], 16)), ws[-1][1], len(ws))) if ws else 'no guest write (host-only or DMA)')
    return out

def main():
    t0 = time.time(); ck = cache_key(); bp = OUT + '/off_%s.json' % ck
    if os.path.exists(bp): off = json.load(open(bp)); off['hash'] = {int(k): v for k, v in off['hash'].items()}; off['pos'] = {int(k): v for k, v in off['pos'].items()}; off['audio'] = {int(k): v for k, v in off['audio'].items()}; off['pic'] = {int(k): v for k, v in off['pic'].items()}
    else: off = run('off', False, FRAMES); json.dump(off, open(bp, 'w'))
    on = run('on', not os.environ.get('OVC_SELFTEST'), FRAMES)   # OVC_SELFTEST=1: OFF vs OFF, must show no divergence
    div = first_div(off, on)
    f_start = min(list(off.get('pic', {}).keys()) or [0])
    def _gfirst(dv): g = {k: v for k, v in dv.items() if k in GAME}; return g and 'picture' in g and g['picture'][0] == min(v[0] for v in g.values())   # judged channels only: 'ram' is reported, not judged (it always differs early with overrides)
    if div and _gfirst(div) and not os.environ.get('OVC_SELFTEST') and (os.path.exists(bp) or (STATE and div['picture'][0] - f_start < 150)):
        # (also a FRESH baseline when the picture divergence comes within 150 frames of a state load: the first pictures after a load depend on how
        # long the load took on the machine at that moment; two OFF runs can differ there with identical RAM)
        # a picture-only first divergence against a CACHED baseline: retake the baseline once. The pictures of the first frames after a state load
        # can differ between two identical OFF runs (same RAM hashes) when one ran on a loaded machine; level_reach on the AOT build (2026-10-12)
        # bisected such a stale baseline into a different 'culprit' every round.
        off2 = run('off', False, FRAMES)
        if off2.get('pic') != off.get('pic'):
            print('OFF baseline from the cache had different pictures than a fresh OFF run (state-load picture noise): baseline retaken', flush=True)
            off = off2; json.dump(off, open(bp, 'w')); div = first_div(off, on)
        if STATE and div and _gfirst(div) and div['picture'][0] - f_start < 150:
            on2 = run('on', True, FRAMES)   # the ON side can carry the same post-load noise: one more ON run, judged on its own
            d2 = first_div(off, on2)
            g2 = {k: v for k, v in d2.items() if k in GAME}
            if not g2 or ('picture' not in g2 or g2['picture'][0] - f_start >= 150): print('ON run repeated: the post-load picture difference did not recur', flush=True); on, div = on2, d2
    def ended(r): return re.sub(r'^stopped pc \S+ (frames \d+)$', r'stopped \1', re.sub(r'steps \d+ ', '', r))   # a normal stop at the frame limit lands on the next poll point: translated code polls at function entries and backward branches, the interpreter on the exact step, so the stop pc is not a result either
    if ended(on['result']) != ended(off['result']):   # native code runs fewer guest instructions: the step count is not a result
        last = max(list(on['pos']) + [0]); div['run'] = (last, 'ON ended "%s", OFF ended "%s"' % (on['result'], off['result']))
    game = {k: v for k, v in div.items() if k in GAME}
    if '--channel' in sys.argv: game = {k: v for k, v in game.items() if k in arg('--channel').split(',')}   # chase one channel (e.g. position) when an earlier one is known
    rep = dict(bin=BIN, tape=TAPE, frames=FRAMES, every=EVERY, active=on['active'], off_result=off['result'], on_result=on['result'],
               channels={k: v for k, v in div.items()}, first=None, window=None, ran_in_window=[], culprits=None, gate='PASS' if not game else 'FAIL')
    if game:
        k, (f, why) = min(game.items(), key=lambda kv: kv[1][0]); rep['first'] = dict(channel=k, frame=f, detail=why)
        prev = [g for g in sorted(off['pos']) if g < f]; lo = max(0, prev[-1] if prev else 0)   # the last sample where the game channels still agreed
        lo = min(lo, max(0, f - 6)); rep['window'] = [lo, f]
        run('ovlog', True, f + 1, ovlog=(lo, f))
        calls = re.findall(r'^\[ovcall\] f(\d+) ([0-9A-F]{8})', open(OUT + '/ovlog/log.txt').read(), re.M)
        seen = []
        for fr, a in calls:
            if a not in seen: seen.append(a)
        rep['ran_in_window'] = seen; rep['last_before'] = calls[-1][1] if calls else None
        if '--bisect' in sys.argv and seen: rep['culprits'] = bisect(seen, off, f, k)
        if '--bisect-all' in sys.argv: rep['culprits'] = bisect([l.strip().replace('fn_', '') for l in open(ENABLED) if l.strip()], off, f, k)   # an interaction with an override that ran before the window: ddmin over the whole list
    if '--ramcheck' in sys.argv: rep['ram'] = ram_report(int(arg('--ramcheck')), min(FRAMES, int(arg('--ramframes', str(FRAMES)))))
    rep['wall_s'] = round(time.time() - t0)
    json.dump(rep, open(OUT + '/report.json', 'w'), indent=1)
    print('overrides active %d; OFF: %s; ON: %s' % (on['active'], off['result'], on['result']))
    for k in ('position', 'level', 'picture', 'audio', 'aram', 'run', 'ram', 'flash'):
        print('  %-9s %s%s' % (k, ('first divergence f%d: %s' % div[k]) if k in div else 'same', '   (reported, not judged: native code leaves different dead bytes)' if k == 'ram' and k in div else ('   (reported, not judged)' if k == 'flash' and k in div else '')))
    if rep['first']:
        print('GATE FAIL. FIRST DIVERGENCE: %s at f%d (%s); window f%d-f%d: %d overrides ran there, the last one %s' % (
            rep['first']['channel'], rep['first']['frame'], rep['first']['detail'], rep['window'][0], rep['window'][1], len(rep['ran_in_window']), rep.get('last_before')))
        if rep['culprits'] is not None: print('CULPRIT(S): %s' % ' '.join(rep['culprits']))
    else: print('GATE PASS: no divergence in position, level, picture, audio over %d frames' % FRAMES)
    for v in on.get('voidret', []): print('VOIDRET ' + v)   # a void native override whose result the game reads: wrong even where nothing diverged yet
    for c in rep.get('ram', []):
        print('  ram f%d: %d bytes in %d regions; new: %s' % (c['frame'], c['bytes'], c['regions'], '; '.join(' '.join(str(x) for x in r) for r in c['new'][:6]) or '-'))

def bisect(cands, off, f, chan):
    """ddmin over the overrides that ran in the window: smallest set that, enabled ALONE, still diverges by frame f (any channel)"""
    def fails(s, tag):
        r = run(tag, True, f + EVERY + 1, only=s)
        d = {k: v for k, v in first_div(off, r).items() if k in GAME and ('--channel' not in sys.argv or k in arg('--channel').split(','))}
        if r['result'] != off['result'] and 'HALT' in r['result']: return True
        return bool(d) and min(v[0] for v in d.values()) <= f
    if not fails(cands, 'bs_all'):
        return ['(interaction with an override that ran before the window: the window set alone does not diverge)']
    c = list(cands); n = 2; it = 0
    while len(c) >= 2:
        chunks = [c[i * len(c) // n:(i + 1) * len(c) // n] for i in range(n)]; red = False
        for ch in chunks:
            it += 1
            if fails(ch, 'bs%d' % it): c = ch; n = 2; red = True; break
        if not red:
            for ch in chunks:
                rest = [x for x in c if x not in ch]; it += 1
                if fails(rest, 'bs%d' % it): c = rest; n = max(n - 1, 2); red = True; break
        if not red:
            if n >= len(c): break
            n = min(len(c), 2 * n)
    return c

def windowed(frames=3000):
    """ON vs OFF in a real WINDOW under the real clock (the gate's opening route, 640x480 at the screen corner, muted): every presented frame's
    48-cell means (TAK2_FRAMEMEAN), then tools/port/flicker.py on both. The deterministic offscreen comparison cannot see presentation problems:
    the 13:40 dangling-else bug presented a placeholder frame after real frames (one-frame tints, heavy flicker windowed with overrides ON)."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import flicker
    res = {}
    for tag, on in (('win_off', False), ('win_on', True)):
        d = OUT + '/' + tag; os.makedirs(d + '/card', exist_ok=True); os.makedirs(d + '/runtime', exist_ok=True)
        open(d + '/runtime/overrides_enabled.txt', 'w').write(open(ENABLED).read()); open(d + '/runtime/overrides_disabled.txt', 'w').write('')
        if os.path.exists(d + '/frames.txt'): os.remove(d + '/frames.txt')
        cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', ENV_DIR, '--iso', ISO] + ([] if os.environ.get('TAK2_NO_WINDOWS') else ['--window']) + ['--fmv', '--fps', '--frames', str(frames), '--card', '--card-dir', d + '/card',
               '--press', '1300:START:4', '--press', '1900:A:4', '--press', '3200:A:4', '--press', '3600:A:4'] + (['--overrides'] if on else [])
        env = dict(os.environ, TAK2_GATELOG='1', TAK2_FRAMEMEAN=d + '/frames.txt', TAK2_PLAY_AUDIO='1', TAK2_AUDIO_MUTE='1', TAK2_WINDOW_SIZE='640x480', TAK2_WINDOW_POS='0,40',
                   TAK2_BOT='3800:-864.6:15.35:0.3:40;7000:-120:6:0.2:0;14250:0:0:100000:0', TAK2_ANCHOR='MeetsDJ.cut:4462')
        for ff in (os.path.join(os.path.dirname(BIN), 'ffmpeg'), R + '/.venv/lib/python3.14/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1', R + '/build/port/stable/ffmpeg'):
            if os.path.exists(ff): env['TAK2_FFMPEG'] = ff; break   # movies must play: they are a third of the presented frames
        for k in ('TAK2_QUERY_CLOCK', 'TAK2_QUERY_CLOCK_JITTER', 'TAK2_HASH_NOSTACK'): env.pop(k, None)   # the real clock, as the player runs it
        wait_load()
        try: lo = run_own(cmd, cwd=d, env=env, capture_output=True, text=True, timeout=3600); lo = lo.stdout + lo.stderr
        except subprocess.TimeoutExpired: lo = ''
        open(d + '/log.txt', 'w').write(lo)
        r, ev = flicker.events(d + '/frames.txt') if os.path.exists(d + '/frames.txt') else ([], [])
        dp = re.search(r'^\[present\] double presents (\d+)', lo, re.M)
        res[tag] = dict(frames=len(r), events=len(ev), first=[e[0] for e in ev[:8]], double_presents=int(dp.group(1)) if dp else -1)
    ok = res['win_on']['frames'] > frames // 2 and res['win_on']['events'] <= 3 and res['win_off']['events'] <= 3 and res['win_on']['double_presents'] <= 0 and res['win_off']['double_presents'] <= 0   # a flickering OFF run is a broken build too; any game frame presented twice fails (deterministic, whether or not the second one reached the screen; -1 = a binary without the counter)
    print('WINDOWED %s: presented frames ON %d / OFF %d; flicker events ON %d (at %s) / OFF %d; double presents ON %d / OFF %d' % ('PASS' if ok else 'FAIL', res['win_on']['frames'], res['win_off']['frames'],
          res['win_on']['events'], res['win_on']['first'], res['win_off']['events'], res['win_on']['double_presents'], res['win_off']['double_presents']))
    json.dump(dict(ok=ok, **res), open(OUT + '/windowed.json', 'w'), indent=1)
    return ok

if __name__ == '__main__':
    if '--windowed' in sys.argv: sys.exit(0 if windowed(int(arg('--frames', '3000'))) else 1)
    main()
