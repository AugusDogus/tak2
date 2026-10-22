#!/usr/bin/env python3
# fn_strings.py LO HI : printable strings referenced (lis+addi pairs) by code in [LO,HI) of the DOL
import sys, struct, re
dol = open('orig/G2FE78/sys/main.dol', 'rb').read()
off = struct.unpack('>18I', dol[0:72]); addr = struct.unpack('>18I', dol[72:144]); size = struct.unpack('>18I', dol[144:216])
def rd(a, n):
    for o, ad, sz in zip(off, addr, size):
        if sz and ad <= a < ad + sz: return dol[o + a - ad: o + a - ad + n]
    return b''
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
last = {}
for a in range(lo, hi, 4):
    w = struct.unpack('>I', rd(a, 4))[0]; op = w >> 26; rt = w >> 21 & 31; ra = w >> 16 & 31
    if op == 15 and ra == 0: last[rt] = (w & 0xffff) << 16
    elif op == 14 and ra in last:
        v = (last[ra] + (w & 0xffff if w & 0xffff < 0x8000 else (w & 0xffff) - 0x10000)) & 0xffffffff
        s = rd(v, 80).split(b'\0')[0]
        if len(s) >= 4 and re.fullmatch(rb'[\x20-\x7e]+', s): print('%08X  %08X  %s' % (a, v, s.decode()))
