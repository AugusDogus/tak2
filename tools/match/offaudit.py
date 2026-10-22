#!/usr/bin/env python3
"""offaudit.py [FN...]: static audit of Equivalent units (default: all) - field offsets.
For every load/store through a register other than r1/r2/r13 the displacement is collected per access kind (word, float, half, byte, double)
in the original asm and in our object (build/G2FE78/src/game/FN.o). A displacement that occurs on one side only and cannot be explained by
base+offset folding (d = d' + k with k an `addi` constant or relocation addend seen on the other side) is reported when BOTH sides have such a
value for the same kind: `fn_8023EB18 f orig[0x14] ours[0x10]` was a float member declared 4 bytes early. A report is a hint, not a proof
(indexed access, loops and struct copies fold differently); confirm with a steered ppcdiff run."""
import re, sys, os, subprocess, collections
OBJDUMP = 'build/binutils/powerpc-eabi-objdump'
KIND = {'lwz': 'w', 'stw': 'w', 'lwzu': 'w', 'stwu': 'w', 'lfs': 'f', 'stfs': 'f', 'lfsu': 'f', 'stfsu': 'f', 'lhz': 'h', 'lha': 'h', 'sth': 'h',
        'lbz': 'b', 'stb': 'b', 'lfd': 'd', 'stfd': 'd'}
def orig(fn):
    p = 'build/G2FE78/asm/game/%s.s' % fn
    if not os.path.exists(p): return None
    mem = collections.defaultdict(set); adj = {0}
    for m in re.finditer(r'\*/\s+(\S+)\s+(.*)', open(p).read()):
        op, a = m.group(1).rstrip('.'), m.group(2)
        for x in re.findall(r'lbl_[0-9A-F]{8}\+(0x[0-9A-Fa-f]+)@', a): adj.add(int(x, 16))
        mm = re.match(r'[rf]\d+, (-?0x[0-9A-Fa-f]+|-?\d+)\(r(\d+)\)$', a)
        if mm and op in KIND and mm.group(2) not in ('1', '2', '13'): mem[KIND[op]].add(int(mm.group(1), 0))
        mm = re.match(r'r\d+, r(\d+), (-?0x[0-9A-Fa-f]+|-?\d+)$', a)
        if mm and op in ('addi', 'subi', 'addic') and mm.group(1) not in ('1', '2', '13'): adj.add(int(mm.group(2), 0) * (-1 if op == 'subi' else 1))
    return mem, adj
def ours(fn):
    p = 'build/G2FE78/src/game/%s.o' % fn
    if not os.path.exists(p): return None
    o = subprocess.run([OBJDUMP, '-d', '-r', p], capture_output=True, text=True).stdout
    mem = collections.defaultdict(set); adj = {0}; lines = o.splitlines()
    for i, l in enumerate(lines):
        m = re.match(r'\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s+(\S+)\s*(.*)', l)
        if not m: continue
        op, a = m.group(1).rstrip('.'), m.group(2)
        if i + 1 < len(lines) and 'R_PPC' in lines[i + 1]:
            mm = re.search(r'R_PPC_\w+\s+\S+?([+-]0x[0-9a-f]+)$', lines[i + 1].strip())
            if mm: adj.add(int(mm.group(1), 16))
            continue
        mm = re.match(r'[rf]\d+,(-?\d+)\(r(\d+)\)$', a)
        if mm and op in KIND and mm.group(2) not in ('1', '2', '13'): mem[KIND[op]].add(int(mm.group(1)))
        mm = re.match(r'r\d+,r(\d+),(-?\d+)$', a)
        if mm and op in ('addi', 'subi', 'addic') and mm.group(1) not in ('1', '2', '13'): adj.add(int(mm.group(2)) * (-1 if op == 'subi' else 1))
    return mem, adj
def audit(fn):
    a, b = orig(fn), ours(fn)
    if a is None or b is None: return None
    (ma, ja), (mb, jb) = a, b
    hits = []
    J = ja | jb | set(-x for x in ja | jb)
    for k in 'wfhbd':
        def unexplained(only, other):
            # d on one side is explained when the other side reaches the same address with one known adjustment
            out = []
            for d in only:
                if any((d - x) in other for x in J): continue
                out.append(d)
            return sorted(out)
        oo = unexplained(ma[k] - mb[k], mb[k]); uo = unexplained(mb[k] - ma[k], ma[k])
        if oo and uo: hits.append('%s orig%s ours%s' % (k, [hex(x) for x in oo[:6]], [hex(x) for x in uo[:6]]))
    return hits
if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if a.startswith('fn_')]
    fns = args or re.findall(r'Object\((?:Equivalent|NonMatching), "game/(fn_[0-9A-F]{8})\.cpp"\)', open('configure.py').read())
    for fn in fns:
        h = audit(fn)
        if h: print(fn, ' | '.join(h))
