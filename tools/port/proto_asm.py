#!/usr/bin/env python3
# proto_asm.py: refine proto_audit.tsv's FEWER rows with the ORIGINAL caller's asm. For each call (bl callee) in the caller, the registers the
# callee's definition reads but the caller's declaration does not pass are classified:
#   SET       the original caller writes the register between its entry / the previous call and this call: it passes a computed value, the
#             native caller passes its own entry value instead -> wrong argument (bug)
#   LEFTOVER  not written, but a call comes before: the original passes what the previous callee left (the native one its entry value) -> suspect
#   PASS      neither: a pure pass-through, the native caller passes the same value (call_with keeps unset registers)
# Writes build/port/proto_asm.tsv; prints the SET / LEFTOVER rows for enabled/verified callers first.
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from proto_asm_lib import *
import re
def classify(caller, callee, need):
    ins = asm.get('fn_' + caller); res = []
    if not ins: return ['noasm']
    for i, (op, args) in enumerate(ins):
        if op == 'bl' and args.split()[0] == 'fn_' + callee:
            w = set(); prev_call = False
            for op2, a2 in reversed(ins[:i]):
                if op2 in ('bl', 'blrl', 'bctrl'): prev_call = True; break
                w |= writes(op2, a2)
            k = 'SET' if need & w else ('LEFTOVER' if prev_call else 'PASS')
            res.append(k + (':' + ','.join(sorted(need & w)) if k == 'SET' else ''))
    return res or ['nocall']
rows = [l.rstrip('\n').split('\t') for l in open(R + '/build/port/proto_audit.tsv')][1:]
out = []
for r in rows:
    if r[0] != 'FEWER': continue
    dni, dnf = map(int, r[2].split('/')); ni, nf = map(int, r[4].split('/'))
    need = {'r%d' % (3 + k) for k in range(ni, min(dni, 8))} | {'f%d' % (1 + k) for k in range(nf, min(dnf, 8))}
    need &= reads_first('fn_' + r[1])   # only registers the callee's original really reads
    if not need: out.append(['UNREAD', r[1], r[3], r[5], '', ''] + r[6:8]); continue
    c = classify(r[3], r[1], need)
    worst = 'SET' if any(x.startswith('SET') for x in c) else ('LEFTOVER' if 'LEFTOVER' in c else ('PASS' if 'PASS' in c else c[0]))
    out.append([worst, r[1], r[3], r[5], ' '.join(sorted(need)), ' '.join(c)] + r[6:8])
order = {'SET': 0, 'LEFTOVER': 1, 'PASS': 2}
out.sort(key=lambda x: (order.get(x[0], 3), {'enabled': 0, 'verified': 1}.get(x[3], 2), x[1]))
with open(R + '/build/port/proto_asm.tsv', 'w') as f:
    f.write('class\tcallee\tcaller\tcaller state\tmissing regs\tper call site\tdefinition params\tdeclaration params\n')
    for x in out: f.write('\t'.join(x) + '\n')
from collections import Counter
c = Counter((x[0], x[3]) for x in out)
for k in ('SET', 'LEFTOVER', 'PASS', 'UNREAD', 'nocall', 'noasm'):
    print('%-8s %4d  (caller enabled %d, verified %d)' % (k, sum(v for (kk, _), v in c.items() if kk == k), c[(k, 'enabled')], c[(k, 'verified')]))
for x in out:
    if x[0] in ('SET',) and x[3] in ('enabled', 'verified'): print('  ' + '  '.join(x[:5]) + '  ' + x[5][:60])

# FIXER section (docs/port/for_port_extra/prototypes.md, appended to docs/for_port.md by fixer_requests.py) and bad_overrides for enabled callers
import time
sets = [x for x in out if x[0] == 'SET']
L = ['## Caller passes fewer arguments than the callee reads (cross-unit prototype mismatch, found by tools/port/proto_asm.py) (%d)' % len(sets), '',
     'Same bytes either way, so matching cannot see it; the native caller passes whatever the register held at its own entry instead of the value the',
     'original computed. Failing input = any call: the register named below is written by the original caller right before the call (SET:reg per call',
     'site, in asm order) and read by the callee before it writes it. Fix: declare the callee with its full parameter list in the caller unit and pass',
     'the value the original leaves there (fn_802AFDE8 -> fn_802B0510: flags = s->flags, idx = c, 1; fn_802057D4 -> fn_80205600: the WRAPPED angle in f1).', '']
for x in sets:
    L.append('- `fn_%s` (src/game/fn_%s.cpp, %s) calls `fn_%s` without %s; callee definition: `(%s)`, caller declaration: `(%s)`; call sites: %s' % (
        x[2], x[2], x[3] if x[3] != '-' else 'not verified', x[1], x[4], x[6] if len(x) > 6 else '?', x[7] if len(x) > 7 else '?', x[5][:120]))
os.makedirs(R + '/docs/port/for_port_extra', exist_ok=True)
open(R + '/docs/port/for_port_extra/prototypes.md', 'w').write('\n'.join(L) + '\n')
bo = open(R + '/docs/port/bad_overrides.md').read(); add = []
for x in sets:
    if x[3] in ('enabled', 'verified') and ('- %s' % x[2]) not in bo and x[2] not in [a[2:10] for a in add]:
        add.append('- %s: passes fewer arguments to fn_%s than it reads (%s set by the original caller, not by the native one); tools/port/proto_asm.py %s' % (x[2], x[1], x[4], time.strftime('%Y-%m-%d')))
if add: open(R + '/docs/port/bad_overrides.md', 'a').write('\n'.join(add) + '\n')
print('prototypes.md: %d rows; bad_overrides: %d added' % (len(sets), len(add)))
