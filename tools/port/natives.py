#!/usr/bin/env python3
# natives.py: script-native table. fn_8002F9E4 (and friends) call fn_802ABC80(fn, "Name", 0) for every native function exposed to the
# game's script VM; this extracts name -> guest function address from the DOL. Writes docs/port/natives.tsv.
import sys, struct; sys.path.insert(0, 'tools/port')
from dolmem import Dol
d = Dol(); out = []
REG = 0x802ABC80
for b, data in d.secs:
    if b > 0x80320000: continue
    n = len(data) // 4; W = struct.unpack('>%dI' % n, data[:n * 4]); regs = {}
    for i, w in enumerate(W):
        op = w >> 26; rd = (w >> 21) & 31; ra = (w >> 16) & 31; imm = w & 0xffff
        if op == 15 and ra == 0: regs[rd] = (imm << 16) & 0xffffffff        # lis
        elif op == 14 and ra in regs and ra == rd: regs[rd] = (regs[ra] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xffffffff   # addi rd, rd, imm
        elif op == 14 and ra in regs: regs[rd] = (regs[ra] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xffffffff
        elif op == 18 and (w & 1):   # bl
            tgt = (b + i * 4 + ((w & 0x03fffffc) - (0x04000000 if w & 0x02000000 else 0))) & 0xffffffff
            if tgt == REG and 3 in regs and 4 in regs:
                nm = d.cstr(regs[4]); fn = regs[3]
                if nm and 0x80000000 <= fn < 0x80340000: out.append((nm, fn))
            regs = {}
open('docs/port/natives.tsv', 'w').write(''.join('%08X\t%s\n' % (f, n) for n, f in out))
print(len(out), 'natives')
