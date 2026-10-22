#!/usr/bin/env python3
# verified_report.py [STATE_TSV...]: merge extra verify state files into build/port/verify_state.tsv (same arithmetic as merge_states.py), write the
# verified list (docs/port/verified_list.txt: functions whose native version matched the original on >= 12 live calls with no mismatch) and
# print the pile sizes: not yet processed (units without a scan row), cannot convert (scan rejects), never called, failed, verified. Appends a
# line to docs/port/overnight2.md with the time, the verified total and what changed.
import sys, os, time, subprocess
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
need = int(os.environ.get('TAK2_VERIFY_NEED', '12'))
state = R + '/build/port/verify_state.tsv'
def load(path):
    acc = {}
    if not os.path.exists(path): return acc
    for l in open(path):
        p = l.rstrip('\n').split('\t')
        if len(p) < 4: continue
        acc[p[0]] = [int(p[1]), int(p[2]), int(p[3]), p[4] if len(p) > 4 else '']
    return acc
acc = load(state)
before = set(a for a, r in acc.items() if r[0] >= need and not r[2])
seed = {}
args = sys.argv[1:]
# --rejudge: rows whose verdict came from a stale binary (build/port/stale.tsv). The first group that CALLS such a row replaces its cumulative
# state (the old verdict, pass or fail, is dropped); the row then leaves the stale list. "on the current build" = verified and not stale.
stale_path = R + '/build/port/stale.tsv'
stale = set(l.split()[0] for l in open(stale_path) if l.strip()) if os.path.exists(stale_path) else None
if '--seed' in args:   # group files that STARTED as a copy of SEED (the verifier loads priors): only their increments are added
    i = args.index('--seed'); seed = load(args[i + 1]); args = args[:i] + args[i + 2:]
for f in args:
    for a, r in load(f).items():
        sd = seed.get(a, [0, 0, 0, ''])
        if stale is not None and not os.environ.get('NO_REJUDGE') and a in stale and r[1] > sd[1]:   # NO_REJUDGE=1: merging a batch from an older binary   # re-judged on the current build: drop the stale verdict
            acc[a] = [0, 0, 0, '']; stale.discard(a)
        q = acc.setdefault(a, [0, 0, 0, ''])
        q[0] += max(r[0] - sd[0], 0); q[1] += max(r[1] - sd[1], 0)
        if r[2] != sd[2]:   # a verdict the group itself produced (not inherited from its seed; a row reset in the cumulative state keeps its reset)
            q[2] = 1 if (q[2] == 1 or r[2] == 1) else (2 if (q[2] == 2 or r[2] == 2) else 0)   # 1 failed (final), 2 blocked (unverifiable: switches threads)
            if r[2] and not q[3]: q[3] = r[3]
with open(state, 'w') as f:
    for a, r in sorted(acc.items()): f.write('%s\t%d\t%d\t%d\t%s\n' % (a, r[0], r[1], r[2], r[3]))
verified = sorted(a for a, r in acc.items() if r[0] >= need and not r[2])
failed = sorted(a for a, r in acc.items() if r[2] == 1)
blocked = sorted(a for a, r in acc.items() if r[2] == 2)
never = sorted(a for a, r in acc.items() if r[1] == 0 and not r[2])
partial = sorted(a for a, r in acc.items() if 0 < r[0] < need and not r[2] and r[1] > 0)
open(R + '/docs/port/verified_list.txt', 'w').write('# %d functions verified live (native == original on >= %d calls, strict comparison), %s\n' % (len(verified), need, time.strftime('%Y-%m-%d %H:%M')) + ''.join(a + '\n' for a in verified))
units = set(x[:-4] for x in os.listdir(R + '/src/game') if x.startswith('fn_') and x.endswith('.cpp'))
scan = {}
if os.path.exists(R + '/build/port/hybrid_scan.tsv'):
    for l in open(R + '/build/port/hybrid_scan.tsv'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 2 and p[0].startswith('fn_'): scan[p[0]] = p[1]
unprocessed = len([u for u in units if u not in scan])
cannot = len([u for u, k in scan.items() if k != 'ok'])
new = sorted(set(verified) - before)
# rows verified before the first batch on a correctly rebuilt binary (build/port/verified_old.tsv, 2026-10-06 04:55): a row counts as verified ON THE
# CURRENT BUILD when it is not in that snapshot or its pass count grew since (re-judged after a reset)
old = {}
if os.path.exists(R + '/build/port/verified_old.tsv'):
    for l in open(R + '/build/port/verified_old.tsv'):
        q = l.rstrip('\n').split('\t')
        if len(q) >= 2: old[q[0]] = int(q[1])
cur = [a for a in verified if a not in old or acc[a][0] > old[a]]
if stale is not None:
    cur = [a for a in verified if a not in stale]
    open(stale_path, 'w').write(''.join(a + '\n' for a in sorted(stale)))
import glob as _g
pp = {}
for pf in _g.glob(R + '/build/port/vs*/*_probe.tsv'):   # probe-driven passes per group (the verifier's TAK2_VERIFY_PROBE_STATE)
    for l in open(pf):
        q = l.split()
        if len(q) >= 2: pp[q[0]] = pp.get(q[0], 0) + int(q[1])
probe_dep = [a for a in verified if pp.get(a, 0) and acc[a][0] - pp[a] < need]   # fewer than `need` passes from calls the game itself made
line = '%s verified %d (of which on the current build %d; reaching 12 only with probe-driven calls: %d) (+%d new: %s), failed %d, never called %d, partial %d, unverifiable (blocks) %d, cannot convert %d, not yet processed %d (units %d, scanned %d)' % (
    time.strftime('%H:%M'), len(verified), len(cur), len(probe_dep), len(new), ' '.join(new[:12]) + (' ...' if len(new) > 12 else ''), len(failed), len(never), len(partial), len(blocked), cannot, unprocessed, len(units), len(scan))
print(line)
open(R + '/docs/port/overnight2.md', 'a').write('- VERIFY ' + line + '\n')
