# usage: gen_calls.py FN  -> prints the straight-line call list of a table/layout function as C++ statements
# (agent C; used for fn_8017D840 (100% match) and fn_8014AB68). Reads build/match/c/q.txt-style asm via fn.py and
# calltrace.py. Handles args of the forms (r3? + 0xN) -> p + 0xN, ((r3? + 0x10000) - 0xN), lwz(r1?[S]) (stack spills of
# p+off recorded by addi/subi/stw in the prologue), lwz(r3?[0xN]) -> F(int, p, 0xN), floats f1=lbl_X -> lbl_X[0].
# Check the output by hand: arguments the pattern does not know raise an exception.
import re, subprocess, sys
fn = sys.argv[1]
asm = subprocess.run(['python3', 'tools/match/fn.py', fn[3:]], capture_output=True, text=True).stdout.splitlines()
lines = [re.sub(r'^/\* .*? \*/\s*', '', l).strip() for l in asm if not l.startswith('##')]
val = {}; slot = {}
for l in lines:
    m = re.match(r'addi (r\d+), r(\d+), (0x[0-9a-f]+)', l)
    if m: val[m.group(1)] = int(m.group(3), 16); continue
    m = re.match(r'addis (r\d+), r\d+, 0x1', l)
    if m: val[m.group(1)] = 0x10000 + 0xdead0000; continue
    m = re.match(r'subi (r\d+), (r\d+), (0x[0-9a-f]+)', l)
    if m and m.group(2) in val and val[m.group(2)] >= 0xdead0000:
        val[m.group(1)] = (val[m.group(2)] - 0xdead0000) - int(m.group(3), 16); continue
    m = re.match(r'stw (r\d+), (0x[0-9a-f]+)\(r1\)', l)
    if m and m.group(1) in val and val[m.group(1)] < 0xdead0000: slot[int(m.group(2), 16)] = val[m.group(1)]
ct = subprocess.run(['python3', 'tools/match/calltrace.py', fn], capture_output=True, text=True).stdout.splitlines()
def w(a):
    m = re.match(r'\(r3\? \+ (0x[0-9a-f]+)\)$', a)
    if m: return 'p + %s' % m.group(1)
    m = re.match(r'\(\(r3\? \+ 0x10000\) - (0x[0-9a-f]+)\)$', a)
    if m: return 'p + 0x%x' % (0x10000 - int(m.group(1), 16))
    m = re.match(r'lwz\(r1\?\[(0x[0-9a-f]+)\]\)$', a)
    if m: return 'p + 0x%x' % slot[int(m.group(1), 16)]
    if a == 'r3?': return 'p'
    raise Exception('unknown arg ' + a)
for l in ct:
    m = re.match(r'\s*\d+\s+CALL (fn_\w+)\((.*)\)((?: f\d=\w+,?)*)\s*$', l)
    if not m: continue
    f, args, rest = m.groups()
    fs = re.findall(r'f(\d)=(\w+)', rest)
    parts = []; d = 0; cur = ''
    for ch in args:
        if ch == '(' or ch == '[': d += 1
        if ch == ')' or ch == ']': d -= 1
        if ch == ',' and d == 0: parts.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): parts.append(cur.strip())
    out = []
    for a in parts:
        mm = re.match(r'lwz\(r3\?\[(0x[0-9a-f]+)\]\)$', a)
        if mm: out.append('F(int, p, %s)' % mm.group(1)); continue
        mm = re.match(r'\(lwz\(r3\?\[(0x[0-9a-f]+)\]\) \+ (0x[0-9a-f]+)\)$', a)
        if mm: out.append('F(int, p, %s) + %d' % (mm.group(1), int(mm.group(2), 16))); continue
        if re.match(r'-?0x[0-9a-f]+$', a): out.append(str(int(a, 16))); continue
        out.append(w(a))
    out += ['%s[0]' % v for _, v in fs]
    print('    %s(%s);' % (f, ', '.join(out)))
