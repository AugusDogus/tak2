# usage: cstr.py ADDR...  -> print the C string at each DOL address (agent C helper)
import struct, sys
dol = open('orig/G2FE78/sys/main.dol', 'rb').read()
o = struct.unpack('>18I', dol[0:72]); a = struct.unpack('>18I', dol[72:144]); s = struct.unpack('>18I', dol[144:216])
def off(va):
    for i in range(18):
        if s[i] and a[i] <= va < a[i] + s[i]: return o[i] + va - a[i]
for x in sys.argv[1:]:
    va = int(x.replace('lbl_', ''), 16); f = off(va)
    if f is None: print(x, 'not in DOL'); continue
    e = dol.index(b'\0', f)
    print('%s: %r' % (x, dol[f:e].decode('latin1')))
