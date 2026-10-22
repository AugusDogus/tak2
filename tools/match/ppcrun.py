#!/usr/bin/env python3
"""ppcrun.py FN [SRC] [--trials N]: the canonical ppcdiff over every run the unit declares.
A unit declares extra steered runs as comment lines  `// ppcdiff-run: ENV=VAL ENV=VAL ...`  (PPC_POKE=a1+0x934=1,... PPC_RET=... PPC_CMPVALS=1 ...);
the plain run (and --sane) always happens. The unit PASSES when every run reports 0 different and at least one trial per run was identical.
Prints the per-run summary, the union of covered original instructions and one final line `PPCRUN FN PASS|FAIL different=D identical=I coverage=C/T`."""
import sys, os, re, subprocess, tempfile
argv = sys.argv[1:]; trials = '100'
if '--trials' in argv:
    k = argv.index('--trials'); trials = argv[k + 1]; del argv[k:k + 2]
args = [a for a in argv if not a.startswith('--')]
fn = args[0]; src = args[1] if len(args) > 1 else 'src/game/%s.cpp' % fn
text = open(src).read()
steered = [m.group(1).strip() for m in re.finditer(r'^//\s*ppcdiff-run:\s*(.*)$', text, re.M)]
# `// ppcdiff-plain: off REASON` drops the unsteered run: only for units whose original is undefined outside the steered input domain
noret = bool(re.search(r'^//\s*ppcdiff-noreturn:\s*\S', text, re.M))
plain = not (re.search(r'^//\s*ppcdiff-plain:\s*off\s+\S', text, re.M) and steered)
# `// ppcdiff-sweep: args=aN [ENV...]` or `poke=ADDR_OR_aN+OFF [ENV...]`: one short run per compare constant (and +-1) found in the original's asm,
# pinning that argument / memory word to it (switch selectors, state fields); ENV words are added to every run (e.g. PPC_POKE=base list is merged)
sweeps = [m.group(1).split() for m in re.finditer(r'^//\s*ppcdiff-sweep:\s*(.*)$', text, re.M)]
def consts():
    asm = subprocess.run(['python3', 'tools/match/fn.py', fn[3:]], capture_output=True, text=True).stdout
    vs = set()
    for m in re.finditer(r'cmpl?wi r\d+, (-?0x[0-9a-fA-F]+|-?\d+)', asm):
        v = int(m.group(1), 0); vs |= {v - 1, v, v + 1}
    return sorted(vs)[:60]
sweep_runs = []
for sw in sweeps:
    kind, _, tgt = sw[0].partition('=')
    base = [w for w in sw[1:]]
    basepoke = ''.join(w[len('PPC_POKE='):] + ',' for w in base if w.startswith('PPC_POKE='))
    rest = ' '.join(w for w in base if not w.startswith('PPC_POKE='))
    vals = consts()
    if kind == 'prange':   # prange=ADDR:LO:HI : every value LO..HI of the memory word ADDR (flag words)
        tgt, lo_, hi_ = tgt.split(':'); kind = 'poke'; vals = list(range(int(lo_, 0), int(hi_, 0) + 1))
    for v in vals:
        if kind == 'args': sweep_runs.append('PPC_ARGS=%s=%d %s %s' % (tgt, v, rest, ('PPC_POKE=' + basepoke.rstrip(',')) if basepoke else ''))
        else: sweep_runs.append('PPC_POKE=%s%s=%d %s' % (basepoke, tgt, v, rest))
runs = ([''] if plain else []) + steered + sweep_runs
cov = tempfile.mktemp(); open(cov, 'w').close()
tot_d = tot_i = tot_s = 0; total = 0; allok = True
import concurrent.futures
tasks = []
for r in runs:
    for sane in (([], ['--sane']) if r in ([''] + steered) else (['--sane'],)): tasks.append((r, sane))
def job(ti):
    n, (r, sane) = ti
    env = dict(os.environ, PPCCOVFILE=cov, LOOPSAFE='1', PPCMAXSTEPS='40000', PRODG_FLAGS='-O2 -ffast-math', OBJTAG='run_' + fn + os.environ.get('OBJSUF', '') + '_j%d' % n)
    for kv in r.split():
        k, _, v = kv.partition('='); env[k] = v
    p = subprocess.run(['python3', 'tools/match/ppcdiff.py', fn, src, '--trials', trials if r in ([''] + steered) else '8'] + sane, capture_output=True, text=True, env=env)
    return ti, p.stdout + p.stderr
with concurrent.futures.ThreadPoolExecutor(int(os.environ.get('PPCJOBS', '4'))) as ex:
    results = list(ex.map(job, list(enumerate(tasks))))
for (n, (r, sane)), o in results:
    m = re.search(r'(\d+) identical, (\d+) different, (\d+) skipped', o)
    c = re.search(r'orig (\d+)/(\d+) inst', o)
    if not m: print('  [%s %s] NO RESULT: %s' % (r, ' '.join(sane), o.strip()[:120])); allok = False; continue
    i, d, s = map(int, m.groups())
    pm_ = re.search(r'calls made so far: (\d+) same, (\d+) different', o)
    if pm_ and int(pm_.group(2)) and not d: d = int(pm_.group(2))   # step-limited trials whose calls already differ are differences too
    tot_d += d; tot_i += i; tot_s += s
    if c: total = int(c.group(2))
    if d: allok = False; print('  [%s %s] %d different: %s' % (r, ' '.join(sane), d, ' | '.join(l.strip() for l in o.splitlines()[2:5])[:240]))
    elif i == 0:
        # `// ppcdiff-noreturn: REASON`: a function that never returns (main loop, thread loop) can only be compared on the calls
        # made before the step limit; such a run passes when that partial comparison is non-empty and clean
        if noret and pm_ and int(pm_.group(1)) > 0 and int(pm_.group(2)) == 0: continue
        allok = False; print('  [%s %s] no identical trial (%d skipped)' % (r, ' '.join(sane), s))
u = set()
for l in open(cov): u |= set(map(int, l.split()))
if os.environ.get('PPCKEEPCOV'): open(os.environ['PPCKEEPCOV'], 'w').write(open(cov).read())
os.remove(cov)
print('PPCRUN %s %s different=%d identical=%d skipped=%d coverage=%d/%d' % (fn, 'PASS' if allok and tot_d == 0 else 'FAIL', tot_d, tot_i, tot_s, len(u), total))
