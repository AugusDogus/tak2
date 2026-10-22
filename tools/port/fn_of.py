#!/usr/bin/env python3
# fn_of.py ADDR... : which function (from build/port/env/funcs.tsv) contains each address
import sys, bisect
fs = sorted((int(l.split()[0], 16), int(l.split()[1], 16)) for l in open('build/port/env/funcs.tsv'))
st = [a for a, _ in fs]
for x in sys.argv[1:]:
    a = int(x, 16); i = bisect.bisect_right(st, a) - 1
    print('%08X in fn_%08X (+0x%X, size 0x%X)' % (a, fs[i][0], a - fs[i][0], fs[i][1]) if i >= 0 else '%08X ?' % a)
