#!/usr/bin/env python3
"""strict_batch.py QUEUE [--jobs N] [--trials T]: strict re-verification of Equivalent units (overnight sweep).
Per unit: ppcrun with PPC_FEQ=1e-5 PPC_EXACTINT=1 over the declared runs; when the union coverage is below 90% and the unit was never
steered by auto_steer, auto_steer runs and ppcrun repeats; then tools/match/mutcheck.py (5 mutants, 6 trials).
Appends one row per unit to docs/strict_sweep.tsv (fn, date, verdict, different, identical, skipped, coverage, percent, mutation, status)
and rewrites the tally at the top of docs/strict_sweep.md. Status: PASS (0 different, >= 90%, every compiled mutant caught),
PASS-LOWCOV (0 different but < 90%), PASS-MUT (0 different, >= 90%, a mutant survived), FAIL (a difference: a bug or a harness
artefact to triage by hand), ERROR/TIMEOUT. Units already in the TSV are skipped; kill with the process group, never by name."""
import sys, os, re, subprocess, signal, concurrent.futures, datetime, threading
Q = sys.argv[1]
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 4
TRIALS = sys.argv[sys.argv.index('--trials') + 1] if '--trials' in sys.argv else '40'
TSV = 'docs/strict_sweep.tsv'; MD = 'docs/strict_sweep.md'
lock = threading.Lock()
done = set()
if os.path.exists(TSV):
    for l in open(TSV):
        if l.startswith('fn_'): done.add(l.split('\t')[0])
steered = set()
for f in ('build/match/autosteer.out', 'build/match/autosteer2.out'):
    if os.path.exists(f):
        for l in open(f):
            if l.startswith('fn_'): steered.add(l.split()[0])
ENV = dict(os.environ, PRODG_FLAGS='-O2 -ffast-math', PPC_FEQ='1e-5', PPC_EXACTINT='1', PPCJOBS='1')
def run(cmd, timeout, tag):
    pr = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, env=dict(ENV, OBJTAG=tag), start_new_session=True)
    try: out, _ = pr.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        os.killpg(pr.pid, signal.SIGKILL); pr.wait(); return None
    return out
def ppcrun(fn):
    o = run(['python3', 'tools/match/ppcrun.py', fn, '--trials', TRIALS], 1500, 'sb_' + fn)
    if o is None: return 'TIMEOUT', None
    ls = [l for l in o.splitlines() if l.startswith('PPCRUN')]
    if not ls: return 'ERROR', o.strip().replace('\n', ' | ')[-200:]
    m = re.search(r'PPCRUN \S+ (\w+) different=(\d+) identical=(\d+) skipped=(\d+) coverage=(\d+)/(\d+)', ls[-1])
    if not m: return 'ERROR', ls[-1][:200]
    return m.group(1), tuple(int(x) for x in m.groups()[1:])
def one(fn):
    v, r = ppcrun(fn)
    note = ''
    if v == 'PASS' and r and r[3] * 100 < 90 * r[4] and fn not in steered:
        run(['python3', 'tools/match/auto_steer.py', fn], 2400, 'as_' + fn)
        v, r = ppcrun(fn); note = 'auto_steer'
    mut = '-'
    if v == 'PASS' and r:
        o = run(['python3', 'tools/match/mutcheck.py', fn, '--max', '5', '--trials', '6'], 2400, 'mu_' + fn)
        m = re.search(r'MUTATION \S+ (\d+)/(\d+)', o or '')
        mut = '%s/%s' % (m.group(1), m.group(2)) if m else 'ERR'
    if v in ('TIMEOUT', 'ERROR'): status = v; row = (v, '-', '-', '-', '-', '-', mut)
    else:
        d, i, s, c, t = r; pct = 100 * c // max(1, t)
        if v != 'PASS': status = 'FAIL'
        elif pct < 90: status = 'PASS-LOWCOV'
        elif mut != '-' and re.match(r'(\d+)/(\d+)', mut) and mut.split('/')[0] != mut.split('/')[1]: status = 'PASS-MUT'
        else: status = 'PASS'
        row = (v, d, i, s, '%d/%d' % (c, t), pct, mut)
    line = '\t'.join([fn, datetime.date.today().isoformat()] + [str(x) for x in row] + [status, note or (r if isinstance(r, str) else '')]) + '\n'
    with lock:
        open(TSV, 'a').write(line); tally()
    return fn + ' ' + status
def tally():
    rows = [l.rstrip('\n').split('\t') for l in open(TSV) if l.startswith('fn_')]
    c = {}
    for r in rows: c[r[9]] = c.get(r[9], 0) + 1
    fixed = sum(1 for l in open('docs/fix_log.tsv') if l.startswith('fn_') and l.split('\t')[1] >= '2026-10-05' and l.split('\t')[3] not in ('harness-noise', 'harness-annotation', 'unresolved-flag') and 'void-return' not in l.split('\t')[3] and 'plain-pointee' not in l.split('\t')[3] and 'undeclared-arg' not in l.split('\t')[3]) if os.path.exists('docs/fix_log.tsv') else 0
    head = ['# Strict re-verification sweep (lower half, < 0x80120000)', '',
            'Tally (%s): done %d, strict PASS %d (of which %d with the rest proven unreachable or a documented PPC_ACCEPT artefact), PASS but coverage < 90%% %d, PASS with a surviving mutant %d, FAIL (to triage) %d, error/timeout %d; semantic fixes logged in fix_log.tsv since 2026-10-05: %d.' % (
                datetime.datetime.now().strftime('%Y-%m-%d %H:%M'), len(rows), c.get('PASS', 0) + c.get('PASS-DEAD', 0) + c.get('PASS-ACCEPT', 0), c.get('PASS-DEAD', 0) + c.get('PASS-ACCEPT', 0), c.get('PASS-LOWCOV', 0), c.get('PASS-MUT', 0), c.get('FAIL', 0), c.get('ERROR', 0) + c.get('TIMEOUT', 0), fixed), '',
            'Rules: ppcrun with PPC_FEQ=1e-5 PPC_EXACTINT=1 over the declared runs (auto_steer when coverage < 90%), then tools/match/mutcheck.py',
            '(5 generic mutants, caught = some declared run reports a difference). Rows: docs/strict_sweep.tsv. Queue: Equivalent units below 0x80120000',
            "whose log row records no strict pass, port-failed / disabled overrides first. PASS-DEAD = below 90% raw, the uncovered instructions are dead code (the note says why); PASS-ACCEPT = the only differences are the unit's documented PPC_ACCEPT artefact (the original reads uninitialised stack). FAIL rows are triaged by hand: a real bug is fixed and logged in",
            'docs/fix_log.tsv + docs/for_port.md; a harness artefact gets a verdict row in fix_log.tsv and the unit is re-run.', '']
    rest = ''
    if os.path.exists(MD):
        t = open(MD).read()
        k = t.find('## Notes')
        rest = t[k:] if k >= 0 else ''
    open(MD, 'w').write('\n'.join(head) + (rest or '## Notes\n'))
if __name__ == '__main__':
    fns = [l.split()[0] for l in open(Q) if l.strip() and l.split()[0] not in done]
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        for r in ex.map(one, fns): print(r, flush=True)
