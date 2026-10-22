# vgen.py NAME VPTR_OFF "slot:decl;slot:decl" -> C++ class text with filler virtual slots.
# slot = (entry delta offset - 8) / 8 (g++ 2.95 vtable: entry = short delta + pfn, header 8 bytes).
# usage in a unit-building shell script: python3 tools/match/vgen.py Obj 0x198 "9:void A();11:..." (';'-separated)
import sys
name, off, spec = sys.argv[1], int(sys.argv[2], 0), sys.argv[3]
d = {}
for it in spec.split(';'):
    if it.strip():
        s, decl = it.split(':', 1); d[int(s)] = decl.strip()
n = max(d) + 1
print('struct %s { char d[0x%x];' % (name, off))
for i in range(n):
    print('    virtual %s;' % d.get(i, 'void s%d()' % i))
print('};')
