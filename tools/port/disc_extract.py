#!/usr/bin/env python3
# disc_extract.py ISO PATH OUT [--list SUBSTR] : extract a file from a GameCube disc image by FST path (case-insensitive), or list matching names
import sys, struct
iso = sys.argv[1]
f = open(iso, 'rb')
h = f.read(0x440); fst, fsz = struct.unpack('>II', h[0x424:0x42c])
f.seek(fst); d = f.read(fsz); n = struct.unpack('>I', d[8:12])[0]; names = d[n * 12:]
ents = []
for i in range(n):
    fl = d[i*12]; no = int.from_bytes(d[i*12+1:i*12+4], 'big'); a, b = struct.unpack('>II', d[i*12+4:i*12+12])
    ents.append((fl, names[no:names.index(b'\0', no)].decode('latin1'), a, b))
paths = {}
def walk(i, pre):
    fl, nm, a, b = ents[i]
    if fl:
        np_ = pre + ('' if i == 0 else nm + '/'); j = i + 1
        while j < b: walk(j, np_); j = ents[j][3] if ents[j][0] else j + 1
    else: paths[(pre + nm).lower()] = (a, b, pre + nm)
walk(0, '')
if sys.argv[3] == '--list':
    for k, (a, b, p) in sorted(paths.items()):
        if sys.argv[2].lower() in k: print('%9d  %s' % (b, p))
    sys.exit()
a, b, p = paths[sys.argv[2].lower()]
f.seek(a); open(sys.argv[3], 'wb').write(f.read(b)); print('wrote', sys.argv[3], b, 'bytes from', p)
