# usage: ab_str.py START END  (hex VAs) -> dump DOL bytes in that range as C-string/word listing
import struct, sys
dol = open('orig/G2FE78/sys/main.dol', 'rb').read()
o = struct.unpack('>18I', dol[0:72]); a = struct.unpack('>18I', dol[72:144]); s = struct.unpack('>18I', dol[144:216])
def off(va):
    for i in range(18):
        if s[i] and a[i] <= va < a[i] + s[i]: return o[i] + va - a[i]
st, en = int(sys.argv[1], 16), int(sys.argv[2], 16)
b = dol[off(st):off(st) + (en - st)]
i = 0
while i < len(b):
    j = b.find(b'\0', i)
    if j < 0: j = len(b)
    t = b[i:j]
    if len(t) >= 2 and all(32 <= c < 127 or c in (9, 10, 13) for c in t):
        print(f'{st+i:08X}: {t.decode()!r}')
        i = (j + 4) & ~3 if False else j + 1
        while i % 4: i += 1
    else:
        print(f'{st+i:08X}: word 0x{int.from_bytes(b[i:i+4],"big"):08X}')
        i += 4
