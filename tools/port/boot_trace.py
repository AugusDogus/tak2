# boot_trace.py - run main.dol from its entry point under tools/port/dolemu.py with the Dolphin SDK stubbed (hle.py),
# recording every function reached.
# usage: python3 tools/port/boot_trace.py [--steps N] [--out FILE] [--verbose] [--stopat ADDR]
import sys, os, re, csv, collections
sys.path.insert(0, os.path.dirname(__file__))
from dolemu import Emu, Halt, M32, s32
import hle

R = os.getcwd()
ap = sys.argv[1:]
MAXSTEPS = 5 * 10 ** 7
OUT = None
VERB = False
STOPAT = None
WATCH = set()
NATIVE_GX = False
ITR = None
MW = set()
ALL = None
i = 0
while i < len(ap):
    if ap[i] == '--steps': MAXSTEPS = int(ap[i + 1]); i += 2
    elif ap[i] == '--out': OUT = ap[i + 1]; i += 2
    elif ap[i] == '--verbose': VERB = True; i += 1
    elif ap[i] == '--all': ALL = ap[i + 1]; i += 2
    elif ap[i] == '--memwatch': MW = set(int(x, 16) for x in ap[i + 1].split(',')); i += 2
    elif ap[i] == '--itrace': ITR = tuple(int(x) for x in ap[i + 1].split(',')); i += 2
    elif ap[i] == '--watch': WATCH = set(int(x, 16) for x in ap[i + 1].split(',')); i += 2
    elif ap[i] == '--native-gx': NATIVE_GX = True; i += 1
    elif ap[i] == '--stopat': STOPAT = int(ap[i + 1], 16); i += 2
    else: i += 1

import bootenv
emu, os_, hlelog = bootenv.make(VERB, NATIVE_GX, MW)
sy = emu.sym_by_name
res = None
def _stop(e):
    if ITR and ITR[0] <= e.steps < ITR[0] + ITR[1]:
        print('IT %d pc %08X %08X r3=%X r4=%X r31=%X lr=%X' % (e.steps, e.pc, e.rw(e.pc), e.r[3], e.r[4], e.r[31], e.lr))
    if e.pc in WATCH:
        def sv(a):
            try:
                t = e.cstr(a, 40)
                return repr(t) if t and all(32 <= ord(c) < 127 for c in t) else ''
            except Exception: return ''
        print('WATCH %08X %s args %s' % (e.pc, e.name(e.pc), ' '.join('%X%s' % (e.r[k], (':' + sv(e.r[k])) if sv(e.r[k]) else '') for k in range(3, 8))), 'lr %08X' % e.lr)
    return STOPAT is not None and e.pc == STOPAT
stop = _stop
try:
    res = emu.run(emu.entry, MAXSTEPS, stop)
except Halt as ex:
    res = 'HALT: %s' % ex
for c in emu.calls[-400:]: print('  recent call %08X %s from %08X (%s)' % (c.target, emu.name(c.target), c.caller, c.kind))
print('  stack (innermost last):', ' <- '.join('%08X' % (a) for a, _ in emu.stack[-14:]))
print('  regs:', ' '.join('r%d=%X' % (k, emu.r[k]) for k in range(0, 14)))
for t in os_.threads.values():
    print('  thread %08X prio %d state %s pc %08X (%s) lr %s' % (t.ptr, t.prio, t.state, t.pc, emu.name(emu.func_of(t.pc)), '%08X' % t.ctx['lr'] if t.ctx else '-'))
print('result:', res, 'steps', emu.steps, 'pc %08X' % emu.pc, 'lr %08X' % emu.lr, 'thread %08X' % os_.current.ptr, 'frames', os_.frames)
seen = collections.OrderedDict()
for c in emu.calls:
    seen.setdefault(c.target, c)
print('distinct functions reached:', len(seen), 'calls', len(emu.calls), 'hle calls', len(hlelog))
with open(os.path.dirname(ALL or 'build/port/x') + '/hle_targets.tsv', 'w') as fo:
    for ad, nm in sorted(set((a, n) for _, a, n, _, _ in hlelog)):
        fo.write('%08X\t%s\t%d\n' % (ad, nm, sum(1 for _, a2, _, _, _ in hlelog if a2 == ad)))
if ALL:
    with open(ALL, 'w') as fo:
        for c in emu.calls:
            fo.write('%d\t%08X\t%s\t%08X\t%s\t%d\n' % (c.step, c.target, emu.name(c.target), c.caller, c.kind, c.depth))
if OUT:
    with open(OUT, 'w') as fo:
        for t, c in seen.items():
            fo.write('%08X\t%s\t%08X\t%s\t%d\n' % (t, emu.name(t), c.caller, c.kind, c.step))
cnt = collections.Counter(n for _, _, n, _, _ in hlelog)
for d in os_.dvdlog[:60]: print('  dvd', d)
if OUT:
    with open(OUT + '.dvd', 'w') as fo:
        for d in os_.dvdlog: fo.write('\t'.join(str(x) for x in d) + '\n')
print('hle:', cnt.most_common(30))
