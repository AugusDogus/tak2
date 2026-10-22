# usage: ab_next.py [N] [START]  -> next N game functions (>= START, default 0x801B0000) with no unit yet
import re, sys, os
n = int(sys.argv[1]) if len(sys.argv) > 1 else 20
start = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x801B0000
done = set(re.findall(r'game/(fn_[0-9A-F]{8})\.cpp', open('config/G2FE78/splits.txt').read()))
out = []
for l in open('config/G2FE78/symbols.txt'):
    m = re.match(r'(fn_([0-9A-F]{8})) = .*type:function size:0x([0-9A-F]+)', l)
    if m and m.group(1) not in done and start <= int(m.group(2), 16) < 0x80300000:
        out.append((int(m.group(2), 16), m.group(1), int(m.group(3), 16) // 4))
out.sort()
for a, f, s in out[:n]: print(f, s)
print(len(out), 'remaining')
