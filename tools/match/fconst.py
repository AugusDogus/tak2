# usage: fconst.py ADDR...  -> print the float (and hex) stored at each DOL address
import struct, sys
dol = open('orig/G2FE78/sys/main.dol', 'rb').read()
o = struct.unpack('>18I', dol[0:72]); a = struct.unpack('>18I', dol[72:144]); s = struct.unpack('>18I', dol[144:216])
def off(va):
    for i in range(18):
        if s[i] and a[i] <= va < a[i] + s[i]: return o[i] + va - a[i]
for x in sys.argv[1:]:
    va = int(x.replace('lbl_', ''), 16); f = off(va)
    if f is None: print(x, 'not in a DOL section (bss?)'); continue
    w = dol[f:f + 4]
    print(f'{x}: {struct.unpack(">f", w)[0]!r}f  (0x{w.hex()})')
