#!/usr/bin/env python3
"""uncov.py FN COVFILE: print the original instructions (index: asm) that no run in COVFILE executed (COVFILE from PPCKEEPCOV=FILE ppcrun.py FN).
Uncovered lines are grouped into ranges with the branch labels around them, which usually names the condition to steer."""
import sys, re, subprocess
fn, cf = sys.argv[1], sys.argv[2]
cov = set()
for l in open(cf): cov |= set(map(int, l.split()))
asm = subprocess.run(['python3', 'tools/match/fn.py', fn[3:]], capture_output=True, text=True).stdout.splitlines()
ins = []; lab = None
for l in asm:
    if l.startswith('##') or not l.strip(): continue
    if re.match(r'\.L_\w+:', l): lab = l.strip(); continue
    ins.append((lab, l.strip())); lab = None
un = [i for i in range(len(ins)) if i not in cov]
print('%s: %d of %d uncovered' % (fn, len(un), len(ins)))
prev = -2
for i in un:
    if i != prev + 1: print('--')
    print('%4d %s %s' % (i, (ins[i][0] or '').ljust(14), ins[i][1][:90]))
    prev = i
