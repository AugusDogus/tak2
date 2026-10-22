#!/usr/bin/env python3
# rescan_list.py LIST: run hybrid_scan.py on the functions in LIST only and merge their rows into build/port/hybrid_scan.tsv
# (hybrid_scan.py --list overwrites the whole file). Prints the status changes.
import sys, os, subprocess, shutil, collections
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
tsv = R + '/build/port/hybrid_scan.tsv'; full = tsv + '.full'
shutil.copy(tsv, full)
r = subprocess.run(['python3', R + '/tools/port/hybrid_scan.py', '--list', sys.argv[1]], capture_output=True, text=True, env=dict(os.environ, SCAN_JOBS=os.environ.get('SCAN_JOBS', '3')))
rows = collections.OrderedDict()
for l in open(full):
    p = l.rstrip('\n').split('\t')
    if p and p[0].startswith('fn_'): rows[p[0]] = l
changes = collections.Counter()
for l in open(tsv):
    p = l.rstrip('\n').split('\t')
    if not p or not p[0].startswith('fn_'): continue
    old = rows.get(p[0], '\t\t').split('\t')[1]
    changes[(old or '-') + ' -> ' + p[1]] += 1
    rows[p[0]] = l
with open(tsv, 'w') as f:
    for l in rows.values(): f.write(l)
for k, v in changes.most_common(): print('%5d %s' % (v, k))
print(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr[-300:])
