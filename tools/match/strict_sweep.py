#!/usr/bin/env python3
"""usage: strict_sweep.py OUT [FN...]  -> ppcrun every Equivalent unit (default: all in configure.py) with the current harness, 4 in parallel,
40 min cap per unit; appends 'FN verdict' lines to OUT (verdict = last PPCRUN line or TIMEOUT)."""
import subprocess, sys, os, re, concurrent.futures as cf
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
out = sys.argv[1]
fns = sys.argv[2:] or re.findall(r'Object\(Equivalent, "game/(fn_[0-9A-F]{8})\.cpp"\)', open('configure.py').read())
done = set(l.split()[0] for l in open(out)) if os.path.exists(out) else set()
fns = [f for f in fns if f not in done]
env = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', PATH=os.getcwd() + '/.venv/bin:' + os.environ['PATH'])
def run(fn):
    e = dict(env, OBJSUF='_ss', OBJTAG='ss_' + fn, PPC_FEQ=os.environ.get('PPC_FEQ', '1e-3'))
    try:
        p = subprocess.run(['python3', 'tools/match/ppcrun.py', fn, f'src/game/{fn}.cpp', '--trials', '3'], capture_output=True, text=True, env=e, timeout=2400)
        lines = [l for l in p.stdout.splitlines() if l.startswith('PPCRUN')]
        v = lines[-1] if lines else 'NORESULT ' + (p.stdout + p.stderr)[-200:].replace('\n', ' ')
        diffs = [l.strip()[:200] for l in p.stdout.splitlines() if 'different:' in l][:2]
    except subprocess.TimeoutExpired:
        v, diffs = 'TIMEOUT', []
    with open(out, 'a') as f: f.write('%s %s %s\n' % (fn, v.replace('PPCRUN ' + fn + ' ', ''), ' || '.join(diffs)))
with cf.ThreadPoolExecutor(4) as ex: list(ex.map(run, fns))
