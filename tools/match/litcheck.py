# usage: litcheck.py SRC...  -> flag float literals whose single-precision bits do not occur in
# the DOL's data (likely off by an ulp from the original constant).
import re, struct, sys
dol = open('orig/G2FE78/sys/main.dol', 'rb').read()
o = struct.unpack('>18I', dol[0:72]); s = struct.unpack('>18I', dol[144:216])
words = set()
for i in range(7, 18):        # data sections
    if s[i]:
        blob = dol[o[i]:o[i] + s[i]]
        words.update(blob[j:j + 4] for j in range(0, len(blob) - 3, 4))
bad = 0
for path in sys.argv[1:]:
    src = open(path).read()
    for m in re.finditer(r'(?<![\w.])(-?\d+\.\d*(?:e[+-]?\d+)?)f\b', src):
        v = float(m.group(1))
        for x in (v, -v):
            if struct.pack('>f', x) in words: break
        else:
            bad += 1
            print(f'{path}: {m.group(0)} -> 0x{struct.pack(">f", v).hex()} not in DOL data')
sys.exit(1 if bad else 0)
