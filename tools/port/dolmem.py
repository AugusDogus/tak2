#!/usr/bin/env python3
# dolmem.py: load main.dol into a flat address->bytes view; helpers used by script-native table lookups
import struct, sys
class Dol:
    def __init__(s, path='orig/G2FE78/sys/main.dol'):
        d = open(path, 'rb').read(); s.secs = []
        off = struct.unpack('>18I', d[0:72]); adr = struct.unpack('>18I', d[72:144]); sz = struct.unpack('>18I', d[144:216])
        for i in range(18):
            if sz[i]: s.secs.append((adr[i], d[off[i]:off[i] + sz[i]]))
    def rd(s, a, n):
        for b, data in s.secs:
            if b <= a and a + n <= b + len(data): return data[a - b:a - b + n]
        return None
    def u32(s, a): r = s.rd(a, 4); return struct.unpack('>I', r)[0] if r else None
    def cstr(s, a):
        for b, data in s.secs:
            if b <= a < b + len(data):
                e = data.index(b'\0', a - b); return data[a - b:e].decode('latin1')
    def find(s, needle):
        out = []
        for b, data in s.secs:
            i = data.find(needle)
            while i >= 0: out.append(b + i); i = data.find(needle, i + 1)
        return out
    def refs(s, addr):   # aligned words equal to addr
        pat = struct.pack('>I', addr); out = []
        for b, data in s.secs:
            i = data.find(pat)
            while i >= 0:
                if (b + i) % 4 == 0: out.append(b + i)
                i = data.find(pat, i + 1)
        return out
if __name__ == '__main__':
    d = Dol()
    for n in sys.argv[1:]:
        for a in d.find(n.encode() + b'\0'):
            print(n, hex(a), [hex(r) for r in d.refs(a)])
