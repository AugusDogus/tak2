#!/usr/bin/env python3
"""aot.py LISTFILE [--out runtime/aot] [--per-file N]

Ahead-of-time translation of guest PowerPC functions to C++ (build time; nothing is generated at run time, so it works on iOS/consoles).
Every non-branch instruction becomes `c.exec(INSN, PC)` with constants, which the compiler folds to the interpreter's own semantics
(runtime/src/ppc_exec.h); branches become gotos / calls. State stays in the Cpu object, so control can be handed back to the interpreter at
any instruction (`AOT_DIV`): anything the translator does not understand (indirect jumps it cannot resolve, conditional calls, branches
into other functions' middles) simply diverts there. LISTFILE: one hex function address per line.
"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dolmem import Dol

args = sys.argv[1:]
lst = args[0]
out = 'runtime/aot'; per = 6
if '--out' in args: out = args[args.index('--out') + 1]
if '--per-file' in args: per = int(args[args.index('--per-file') + 1])
MAXSZ = int(args[args.index('--max-size') + 1], 0) if '--max-size' in args else 0x4000   # function size limit in bytes (whole-game build: 0x10000)
dol = Dol()
sizes = {}
for l in open('build/port/env/funcs.tsv'):
    a, s = l.split(); sizes[int(a, 16)] = int(s, 16)
fstarts = set(sizes)
os.makedirs(out, exist_ok=True)

def sx(v, bits): return v - (1 << bits) if v & (1 << (bits - 1)) else v

def words(a, n):
    d = dol.rd(a, n)
    return None if d is None else struct.unpack('>%dI' % (n // 4), d)

def jump_table(ws, start, k):
    """entries of the jump table used by the bctr at index k (const-propagating lis/addi/ori), or None"""
    const = {}
    # find mtctr rX before k
    ctr_reg = None
    for j in range(k - 1, max(-1, k - 6), -1):
        w = ws[j]
        if w >> 26 == 31 and (w >> 1) & 0x3ff == 467 and (((w >> 16) & 31) | (((w >> 11) & 31) << 5)) == 9: ctr_reg = (w >> 21) & 31; mt = j; break
    if ctr_reg is None: return None
    base = None
    for j in range(mt - 1, max(-1, mt - 8), -1):
        w = ws[j]
        if w >> 26 == 31 and (w >> 1) & 0x3ff == 23 and (w >> 21) & 31 == ctr_reg: lw = j; ra = (w >> 16) & 31; rb = (w >> 11) & 31; break
    else: return None
    for j in range(0, lw):   # linear const propagation (labels ignored; entries are validated below)
        w = ws[j]; op = w >> 26; rd = (w >> 21) & 31; ra_ = (w >> 16) & 31; imm = w & 0xffff
        if op == 15: const[rd] = ((const.get(ra_, 0) if ra_ else 0) + (imm << 16)) & 0xffffffff if (ra_ == 0 or ra_ in const) else None
        elif op == 14: const[rd] = ((const.get(ra_) if ra_ else 0) + sx(imm, 16)) & 0xffffffff if (ra_ == 0 or const.get(ra_) is not None) else None
        elif op == 24: const[ra_] = (const.get(rd) | imm) if const.get(rd) is not None else None
    for r in (ra, rb):
        if const.get(r) is not None: base = const[r]
    if base is None: return None
    ents = []
    for e in range(512):
        v = dol.u32(base + 4 * e)
        if v is None or v % 4 or not (start <= v < start + len(ws) * 4): break
        ents.append(v)
    return ents or None

def gen(fn):
    size = sizes.get(fn)
    if not size or size > MAXSZ: return None
    ws = words(fn, size)
    if ws is None: return None
    end = fn + size
    labels = set(); tables = {}
    for k, w in enumerate(ws):
        pc = fn + 4 * k; op = w >> 26
        if op == 18 and not (w & 1):
            tgt = ((0 if w & 2 else pc) + sx(w & 0x03fffffc, 26)) & 0xffffffff
            if fn <= tgt < end: labels.add(tgt)
        elif op == 16 and not (w & 1):
            tgt = ((0 if w & 2 else pc) + sx(w & 0xfffc, 16)) & 0xffffffff
            if fn <= tgt < end: labels.add(tgt)
        elif op == 19 and ((w >> 1) & 0x3ff) == 528 and not (w & 1) and ((w >> 21) & 31) == 20:
            t = jump_table(ws, fn, k)
            if t: tables[pc] = t; labels.update(t)
    L = []
    emit = L.append
    emit('void aot_%08X(Cpu& c) {' % fn)
    emit('    const u32 ret0 = c.lr;')
    emit('    if (c.aot_tick(0x%08Xu)) return;' % fn)
    n = 0
    def flush():
        nonlocal n
        if n: emit('    c.steps += %d;' % n); n = 0
    for k, w in enumerate(ws):
        pc = fn + 4 * k; op = w >> 26; nxt = pc + 4
        if pc in labels: flush(); emit('L_%08X:;' % pc)
        rd = (w >> 21) & 31; ra = (w >> 16) & 31; lk = w & 1
        def div_here(): flush(); emit('    AOT_DIV(0x%08Xu);' % pc)
        if op == 18:
            tgt = ((0 if w & 2 else pc) + sx(w & 0x03fffffc, 26)) & 0xffffffff
            n += 1; flush()
            if lk and tgt in number: emit('    if (c.aot_bl(%d, 0x%08Xu, 0x%08Xu, 0x%08Xu)) return;' % (number[tgt], tgt, nxt, pc))
            elif lk: emit('    if (c.aot_call(0x%08Xu, 0x%08Xu, 0x%08Xu, 0)) return;' % (tgt, nxt, pc))
            elif fn <= tgt < end:
                if tgt <= pc: emit('    if (c.aot_tick(0x%08Xu)) return;' % tgt)
                emit('    goto L_%08X;' % tgt)
            elif tgt in fstarts:
                emit('    c.aot_tail(0x%08Xu, 0x%08Xu); return;' % (tgt, pc))
            else: emit('    AOT_DIV(0x%08Xu);' % tgt)
        elif op == 16:
            if lk: n_save = n; div_here(); continue
            tgt = ((0 if w & 2 else pc) + sx(w & 0xfffc, 16)) & 0xffffffff
            n += 1; flush()
            emit('    if (c.bc_ok(%d, %d)) {' % (rd, ra))
            if fn <= tgt < end:
                if tgt <= pc: emit('        if (c.aot_tick(0x%08Xu)) return;' % tgt)
                emit('        goto L_%08X;' % tgt)
            else: emit('        AOT_DIV(0x%08Xu);' % tgt)
            emit('    }')
        elif op == 19 and ((w >> 1) & 0x3ff) == 16:      # bclr
            if lk and rd == 20: n += 1; flush(); emit('    { u32 t = c.lr & ~3u; if (c.aot_call(t, 0x%08Xu, 0x%08Xu, 1)) return; }' % (nxt, pc))
            elif lk: div_here(); continue
            elif rd == 20: n += 1; flush(); emit('    AOT_RET;')
            else: n += 1; flush(); emit('    if (c.bc_ok(%d, %d)) AOT_RET;' % (rd, ra))
        elif op == 19 and ((w >> 1) & 0x3ff) == 528:     # bcctr
            if rd != 20: div_here(); continue
            if lk: n += 1; flush(); emit('    if (c.aot_call(c.ctr & ~3u, 0x%08Xu, 0x%08Xu, 2)) return;' % (nxt, pc))
            else:
                n += 1; flush()
                if pc in tables:
                    emit('    switch (c.ctr & ~3u) {')
                    for t in sorted(set(tables[pc])): emit('    case 0x%08Xu: goto L_%08X;' % (t, t))
                    emit('    default: AOT_DIV(c.ctr & ~3u);')
                    emit('    }')
                else: emit('    AOT_DIV(c.ctr & ~3u);')
        else:
            if op == 31 and ((w >> 1) & 0x3ff) in (371,): flush(); n += 0   # mftb / mfspr: make `steps` exact
            emit('    c.exec(0x%08Xu, 0x%08Xu);' % (w, pc)); n += 1
    flush()
    emit('    AOT_DIV(0x%08Xu);' % end)
    emit('}')
    return '\n'.join(L)

fns = [int(l.split()[0], 16) for l in open(lst) if l.strip()]
number = {}   # the functions that gen() translates, in their order: Cpu::aot_near has them by this number
for fn in fns:
    if sizes.get(fn) and sizes[fn] <= MAXSZ and words(fn, sizes[fn]) is not None: number[fn] = len(number)
done = []; skipped = 0
files = []
cur = []
for fn in fns:
    g = gen(fn)
    if g is None: skipped += 1; continue
    cur.append((fn, g)); done.append(fn)
    if len(cur) >= per: files.append(cur); cur = []
if cur: files.append(cur)
written = set()
def write(name, text):   # leaves an unchanged file alone, so a second build compiles nothing
    p = os.path.join(out, name); written.add(name)
    if not os.path.exists(p) or open(p).read() != text: open(p, 'w').write(text)
assert done == list(number), 'Cpu::aot_bl calls by these numbers'
hdr = '#define PPC_AOT_TU 1\n#include "ppc_exec.h"\n#define AOT_DIV(a) do { c.pc = (a); c.aot_div = true; return; } while (0)\n#define AOT_RET do { if (c.lr != ret0) { c.pc = c.lr & ~3u; c.aot_div = true; } return; } while (0)\n'
for i, grp in enumerate(files):
    write('aot_g%04d.cpp' % i, hdr + '\n'.join(g for fn, g in grp) + '\n')
tab = ['#include "ppc.h"'] + ['void aot_%08X(Cpu&);' % fn for fn in done] + ['void install_aot(Cpu& cpu) {'] + ['    cpu.set_aot(0x%08Xu, aot_%08X);' % (fn, fn) for fn in done] + ['}', 'int aot_count() { return %d; }' % len(done)]
write('aot_table.cpp', '\n'.join(tab) + '\n')
for f in os.listdir(out):
    if f.startswith('aot_') and f.endswith('.cpp') and f not in written: os.remove(os.path.join(out, f))
print('translated %d functions into %d files (%d skipped)' % (len(done), len(files), skipped))
