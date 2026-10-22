#!/usr/bin/env python3
# ret_reads.py: for every call site in the original asm (bl / blrl / bctrl at A), whether the code at the return address A+4 reads the result
# (r3 = 1, f1 = 2; 4 / 8 = r3 / f1 reach this function's return unchanged: the runtime then checks the next caller up the stack) before writing it (straight-line scan up to the next branch or call). Plus the list of overrides whose conversion
# returns void (build/port/gm/*/meta.json). With TAK2_VOIDRET=1 the runtime logs a void native override returning to a site that reads r3/f1:
# the original returned a value there (fn_802599D8, a pool allocator called through a vtable, returned the new node; the native one returned
# its entry r3, and the opening jumped to 0). Writes build/port/ret_reads.tsv and build/port/void_overrides.txt.
import os, re, glob, json
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import sys; sys.path.insert(0, R + '/tools/port')
from proto_asm_lib import writes
n = 0; out = []
for p in glob.glob(R + '/build/G2FE78/asm/**/*.s', recursive=True):
    lines = []; lab = {}
    for l in open(p, errors='replace'):
        m = re.match(r'^(\.L_[0-9A-F]+):', l)
        if m: lab[m.group(1)] = len(lines); continue
        m = re.match(r'^/\* ([0-9A-F]{8}) [0-9A-F]{8}\s+[0-9A-F ]{11} \*/\s+(\S+)\s*(.*)$', l)
        if m: lines.append((int(m.group(1), 16), m.group(2), m.group(3)))
        elif l.startswith('.endfn') or l.startswith('.fn '): lines.append(None)
    for i, x in enumerate(lines):
        if not x or x[1] not in ('bl', 'blrl', 'bctrl'): continue
        mask = 0; w = set(); j = i + 1; steps = 0
        while j < len(lines) and steps < 60:
            y = lines[j]; steps += 1
            if not y: break
            a, op, args = y
            regs = re.findall(r'\b([rf]\d+)\b', args)
            ww = writes(op, args)
            srcs = regs if (op.startswith('st') or op.startswith('cmp') or op.startswith('fcmp') or op.startswith('tw')) else (regs[1:] if regs and regs[0] in ww else regs)
            if 'r3' in srcs and 'r3' not in w: mask |= 1
            if 'f1' in srcs and 'f1' not in w: mask |= 2
            w |= ww
            if op == 'blr':   # the result passes through to this function's own caller (unless overwritten on the way)
                if 'r3' not in w and not mask & 1: mask |= 4
                if 'f1' not in w and not mask & 2: mask |= 8
                break
            if op == 'b' and re.search(r'\.L_[0-9A-F]+', args) and re.search(r'\.L_[0-9A-F]+', args).group(0) in lab:
                j = lab[re.search(r'\.L_[0-9A-F]+', args).group(0)]; continue   # follow jumps to the epilogue
            if op.startswith('b'): break
            j += 1
        if mask: out.append('%08X %d\n' % (x[0] + 4, mask)); n += 1
open(R + '/build/port/ret_reads.tsv', 'w').write(''.join(sorted(out)))
voids = []
for p in glob.glob(R + '/build/port/gm/fn_*/meta.json'):
    try: m = json.load(open(p))
    except ValueError: continue
    if m.get('ret_class') == 'void' or m.get('ret') == 'void': voids.append(m['fn'][3:])
# a void function whose original only ever returns its INCOMING r3 / f1 (or nothing at all) behaves the same natively (the native version leaves those
# registers as they were): not a candidate (fn_802C1074, fn_8020BEC4 were false reports of that kind)
import void_ret_audit as _v
_al = _v.load_with_labels()
def _changes_result(a):
    ins = _al.get('fn_' + a)
    if not ins: return True
    return any(x != 'entry' for x in _v.defs_at_returns(ins, 'r3')) or any(x != 'entry' for x in _v.defs_at_returns(ins, 'f1'))
n0 = len(voids); voids = [a for a in voids if _changes_result(a)]
print('void overrides whose original may return something other than its incoming r3/f1: %d of %d' % (len(voids), n0))
open(R + '/build/port/void_overrides.txt', 'w').write(''.join(a + '\n' for a in sorted(voids)))
print('ret_reads.tsv: %d return sites read r3/f1; void_overrides.txt: %d' % (n, len(voids)))
