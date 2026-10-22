import re,sys,glob
# usage: fn.py ADDR...  -> print asm of functions
want=set(a.upper() for a in sys.argv[1:])
found=set()
for f in sorted(glob.glob('build/G2FE78/asm/auto_01_*_text.s')):
    cur=None
    for line in open(f):
        m=re.match(r'\.fn (\S+),',line)
        if m:
            cur = m.group(1) if m.group(1)[-8:] in want and m.group(1)[-8:] not in found else None   # stale asm files repeat functions
            if cur: print('##',cur); found.add(m.group(1)[-8:])
            continue
        if cur:
            if line.startswith('.endfn'): cur=None; print(); continue
            print(re.sub(r'/\* [0-9A-F]{8} [0-9A-F]{8}  ','/* ',line.rstrip()))

# functions that already have their own unit: read the per-unit asm file
import os
for a in sorted(want - found):
    f = 'build/G2FE78/asm/game/fn_%s.s' % a
    if not os.path.exists(f): continue
    print('## fn_' + a)
    inside = False
    for line in open(f):
        if line.startswith('.fn '): inside = True; continue
        if line.startswith('.endfn'): print(); break
        if inside and line.strip() and not line.startswith('#'):
            print(re.sub(r'/\* [0-9A-F]{8} [0-9A-F]{8}  ','/* ',line.rstrip()))
