#!/usr/bin/env python3
# allon.py BIN [--rounds N] [--jobs J]: the ALL-ON discovery build in build/port/allon/: every function that converts (hybrid_scan ok, generated), minus
# those that FAILED live verification (verify_state bad=1), docs/port/bad_overrides.md and runtime/overrides_disabled.txt - verified or not.
# Inputs are deterministic replays (TAK2_QUERY_CLOCK): the opening = the 15000-frame gate-route tape, each level = its fuzz tape from level_reach.py.
# On a halt, crash or hang (no output for 120 s: SIGUSR1 to OUR child prints the native-override ring, then its process group is killed) the
# last native functions that ran are printed with the unverified ones marked; a ddmin over that ring (the rest of the list stays on) confirms the
# culprit(s), which are disabled (build/port/allon/disabled.txt) and reported for FIXER (docs/port/for_port_extra/allon.md). Repeats until every input
# passes or --rounds is reached. Writes build/port/allon/REPORT.md after every round. Never kills anything by name.
import os, sys, re, json, time, shutil, signal, subprocess, concurrent.futures as cf
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from procutil import popen_own, kill_own
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
def arg(n, d=None): return sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
BIN = os.path.abspath(sys.argv[1]); A = R + '/build/port/allon'; os.makedirs(A, exist_ok=True)
ISO = os.path.join(R, 'orig/G2FE78/game.iso')
JOBS = int(arg('--jobs', '4')); ROUNDS = int(arg('--rounds', '12'))
def say(*a):
    s = time.strftime('%H:%M ') + ' '.join(str(x) for x in a); print(s, flush=True); open(A + '/allon.log', 'a').write(s + '\n')

def base_list():
    gen = set(m.group(1) for m in re.finditer(r'0x([0-9A-F]{8})', re.search(r'host_override_addrs\(\) \{ return \{(.*?)\}; \}', open(R + '/runtime/generated/overrides.cpp').read(), re.S).group(1)))
    ok = set(l.split('\t')[0][3:] for l in open(R + '/build/port/hybrid_scan.tsv') if '\tok' in l)
    rows = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(R + '/build/port/verify_state.tsv') if l.strip()}
    failed = set(a for a, r in rows.items() if len(r) > 3 and r[3] == '1')
    bad = set(a.upper() for l in re.findall(r'(?m)^- ([^:\n]*)', open(R + '/docs/port/bad_overrides.md').read()) for a in re.findall(r'\b([0-9A-Fa-f]{8})\b', l))   # every address before the ':' of a top-level entry (pairs too)
    dis = set(l.split()[0].upper() for l in open(R + '/runtime/overrides_disabled.txt') if l.strip() and not l.startswith('#'))
    mine = set(l.strip() for l in open(A + '/disabled.txt')) if os.path.exists(A + '/disabled.txt') else set()
    st = set(l.strip() for l in open(R + '/build/port/stale.tsv') if l.strip())
    verified = set(a for a, r in rows.items() if len(r) > 3 and r[3] == '0' and int(r[1]) >= 12 and a not in st)
    return sorted((gen & ok) - failed - bad - dis - mine), verified

def inputs():
    ins = [('opening', R + '/build/port/routetape_long/route15000.t2rec', None, 15000)]
    for d in sorted(os.listdir(R + '/build/port/level_reach')) if os.path.isdir(R + '/build/port/level_reach') else []:
        t = R + '/build/port/level_reach/%s/fuzz.t2rec' % d; st = R + '/build/port/states/%s.t2state' % d
        if os.path.exists(t) and os.path.exists(st):
            j = json.load(open(R + '/build/port/level_reach.json')).get(d, {}) if os.path.exists(R + '/build/port/level_reach.json') else {}
            if j.get('f0'): ins.append((d, t, st, j['f0'] + j.get('frames', 1800)))
    return ins

def run(tag, enabled, tape, state, frames):
    d = A + '/runs/' + tag; shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/card'); os.makedirs(d + '/runtime')
    open(d + '/runtime/overrides_enabled.txt', 'w').write(''.join(x + '\n' for x in enabled)); open(d + '/runtime/overrides_disabled.txt', 'w').write('')
    cmd = [BIN, '--dol', R + '/orig/G2FE78/sys/main.dol', '--env', R + '/build/port/env', '--iso', ISO, '--replay', tape, '--no-fmv', '--frames', str(frames),
           '--card', '--card-dir', d + '/card', '--overrides'] + (['--load-state', state] if state else [])
    env = dict(os.environ, TAK2_QUERY_CLOCK='1', TAK2_AUDIO_MUTE='1', TAK2_GATELOG='1', TAK2_CRASHBT='1', AURORA_HIDDEN='1')
    while os.getloadavg()[0] > float(os.environ.get('TAK2_LOAD_FACTOR', '2')) * os.cpu_count(): time.sleep(20)
    out = open(d + '/log.txt', 'w'); p = popen_own(cmd, cwd=d, env=env, stdout=out, stderr=subprocess.STDOUT)
    last, t0, hung = -1, time.time(), False
    while p.poll() is None:
        time.sleep(5); sz = os.path.getsize(d + '/log.txt')
        if sz != last: last, tl = sz, time.time()
        elif time.time() - tl > 120 * max(1.0, os.getloadavg()[0] / os.cpu_count()) or time.time() - t0 > 5400 * max(1.0, os.getloadavg()[0] / os.cpu_count()):   # a starved game (load far above the core count) is not a hung one
            try: os.kill(p.pid, signal.SIGUSR1); time.sleep(2)   # our own child: print the ring
            except ProcessLookupError: pass
            kill_own(p); hung = True
    out.close(); txt = open(d + '/log.txt', errors='replace').read()
    ring = re.findall(r'\[ovring\][^:]*:((?: [0-9A-F]{8})*)', txt); ring = ring[-1].split() if ring else []
    halt = re.search(r'^result: (HALT.*)$', txt, re.M); crash = re.search(r'^\*\*\* signal (\d+) at address (\S+)', txt, re.M)
    fr = re.findall(r'^\[gate\] f(\d+) ', txt, re.M); lastf = int(fr[-1]) if fr else 0
    bt = txt[crash.start():] if crash else ''   # backtrace frames innermost first; the invoke bridge (gm_invoke_fn_X) counts too: an inlined body crashes there
    named = re.findall(r'(?:host_fn_|gm_invoke_fn_)([0-9A-F]{8})', bt) if crash else []
    ga = re.search(r'^\*\*\* guest address ([0-9A-F]{8})', txt, re.M)
    if ga and not (0x80000000 <= int(ga.group(1), 16) < 0x81800000): named = []   # a bad guest POINTER dereferenced natively (the interpreter's "bad read"): the dereferencing function is the victim; search the ring for the corrupter
    bad = bool(halt) or bool(crash) or hung
    why = ('HANG at f%d' % lastf) if hung else (halt.group(1)[:120] if halt else ('crash signal %s at %s (f%d)%s' % (crash.group(1), crash.group(2), lastf, (' in host_fn_' + named[0]) if named else '') if crash else ''))
    return dict(bad=bad, why=why, ring=ring, frame=lastf, named=named[:1])

def ddmin_ring(full, cands, inp):
    """smallest subset T of cands such that (full - cands + T) still fails on inp (same input, up to the failure frame + margin).
    The ring is only trusted when the run PASSES without it; otherwise the culprit lies outside the ring and the whole list is searched
    (before 2026-10-10 this check was missing and ddmin collapsed onto the first ring member: 119 innocent culprits, 18 for the opening's f18 halt)."""
    name, tape, state, frames = inp; n = [0]
    def fails(base, T):
        n[0] += 1; r = run('dd_%s_%d' % (name, n[0]), sorted(set(base) | set(T)), tape, state, frames); return r['bad']
    base = [x for x in full if x not in set(cands)]
    if not fails(base, cands): return None
    if cands and fails(base, []):
        say('  %s: still fails without the ring: searching the whole list (%d functions)' % (name, len(full)))
        base, cands = [], list(full)
        if fails([], []): say('  %s: fails with NO override on: not an override problem' % name); return None
    c = list(cands); k = 2
    while len(c) >= 2:
        ch = [c[i * len(c) // k:(i + 1) * len(c) // k] for i in range(k)]; red = False
        for x in ch:
            if fails(base, x): c = x; k = 2; red = True; break
        if not red:
            for x in ch:
                rest = [y for y in c if y not in x]
                if fails(base, rest): c = rest; k = max(k - 1, 2); red = True; break
        if not red:
            if k >= len(c): break
            k = min(len(c), 2 * k)
    say('  %s: minimal failing set after %d runs: %s' % (name, n[0], ' '.join(c)))
    if len(c) > 6:   # ddmin cannot shrink an intermittent failure: a huge "minimal" set means flaky input, not a 30-function interaction
        again = sum(1 for _ in range(2) if fails(base, c)) + sum(1 for _ in range(2) if not fails(base, []))
        say('  %s: %d functions is too many to be a real culprit set (re-check %d/4 consistent): recorded as a lead, nothing disabled' % (name, len(c), again))
        open(A + '/leads.txt', 'a').write('%s\t%s\t%s\n' % (time.strftime('%Y-%m-%d %H:%M'), name, ' '.join(c)))
        return None
    return c

def report(state):
    L = ['# All-on discovery build (tools/port/allon.py)', '', 'Every function that converts, minus failed live verification, bad_overrides and the disabled list - verified or not -',
         'run natively on deterministic replays (the opening on the 15000-frame gate-route tape, each level state on its fuzz tape).', '',
         '- binary: %s' % BIN, '- functions on (latest round): %d (of which unverified: %d)' % (state['n'], state['unverified']), '- rounds: %d' % state['round'], '',
         '## Inputs (latest round)', '', '| input | result |', '|---|---|']
    for k, v in state['results'].items(): L.append('| %s | %s |' % (k, 'PASS' if not v['bad'] else 'FAIL: ' + v['why'].replace('|', '/')))
    L += ['', '## Culprits found (disabled here, sent to FIXER)', '']
    for c in state['culprits']: L.append('- `fn_%s`: %s (input %s; last native functions before it: %s)' % (c['fn'], c['why'], c['input'], ' '.join(c['ring'][-8:])))
    if not state['culprits']: L.append('none yet')
    open(A + '/REPORT.md', 'w').write('\n'.join(L) + '\n')

def main():
    shutil.copy(BIN, A + '/tak2') if not os.path.exists(A + '/tak2') or os.path.getmtime(A + '/tak2') < os.path.getmtime(BIN) else None
    state = json.load(open(A + '/state.json')) if os.path.exists(A + '/state.json') else dict(round=0, culprits=[], results={})
    for rnd in range(ROUNDS):
        full, verified = base_list(); unv = [x for x in full if x not in verified]
        state.update(round=state['round'] + 1, n=len(full), unverified=len(unv))
        say('round %d: %d functions on (%d unverified)' % (state['round'], len(full), len(unv)))
        ins = inputs()
        with cf.ThreadPoolExecutor(JOBS) as ex: res = dict(zip([i[0] for i in ins], ex.map(lambda i: run('r%d_%s' % (state['round'], i[0]), full, i[1], i[2], i[3]), ins)))
        state['results'] = {k: dict(bad=v['bad'], why=v['why']) for k, v in res.items()}
        fails = [(k, v) for k, v in res.items() if v['bad']]
        say('round %d: %d of %d inputs pass; failures: %s' % (state['round'], len(ins) - len(fails), len(ins), '; '.join('%s %s' % (k, v['why']) for k, v in fails) or '-'))
        report(state); json.dump(state, open(A + '/state.json', 'w'), indent=1)
        if not fails: break
        new = []
        def search(kv):
            k, v = kv; inp = next(i for i in ins if i[0] == k)
            if v['named'] and v['named'][0] not in verified: return k, v, v['named']
            if v['named']:   # a VERIFIED function crashing natively is most likely fed corrupt data (heap routines at the opening): search first, blame it only if nothing else turns up
                say('  %s: crash in verified fn_%s: searching for the corrupter first' % (k, v['named'][0]))
                cul = ddmin_ring(full, [x for x in dict.fromkeys(v['ring']) if x in set(full)], (inp[0], inp[1], inp[2], v['frame'] + 300))
                return k, v, cul or v['named']
            cands = [x for x in dict.fromkeys(v['ring']) if x in set(full)]
            say('  %s: ring %s (unverified among them: %s)' % (k, ' '.join(cands), ' '.join(x for x in cands if x not in verified) or '-'))
            return k, v, ddmin_ring(full, cands, (inp[0], inp[1], inp[2], v['frame'] + 300))
        with cf.ThreadPoolExecutor(JOBS) as ex: found = list(ex.map(search, fails))
        for k, v, cul in found:
            if not cul: say('  %s: not reproduced: left for the next round' % k); continue
            for c in cul:
                if c in [x['fn'] for x in state['culprits']] or c in new: continue
                new.append(c); state['culprits'].append(dict(fn=c, why=v['why'], input=k, ring=v['ring'], verified=c in verified))
                say('  culprit fn_%s (%s) on %s: %s' % (c, 'verified' if c in verified else 'UNVERIFIED', k, v['why']))
        if not new: say('round %d: no culprit confirmed, stopping' % state['round']); break
        open(A + '/disabled.txt', 'a').write(''.join(c + '\n' for c in new))
        L = ['## All-on discovery culprits (tools/port/allon.py; deterministic replays with TAK2_QUERY_CLOCK, everything that converts on)', '',
             'Reproduce: `TAK2_QUERY_CLOCK=1 tak2 --replay <tape> [--load-state <state>] --overrides` with build/port/allon/runs/<run>/runtime/overrides_enabled.txt;',
             'the run log ends with the halt / crash and `[ovring]`, the last native functions entered.', '']
        for c in state['culprits']: L.append('- `fn_%s` (%s): %s on %s; native functions just before: %s' % (c['fn'], 'verified' if c['verified'] else 'not yet verified', c['why'], c['input'], ' '.join(c['ring'][-8:])))
        open(R + '/docs/port/for_port_extra/allon.md', 'w').write('\n'.join(L) + '\n')
        report(state); json.dump(state, open(A + '/state.json', 'w'), indent=1)

if __name__ == '__main__': main()
