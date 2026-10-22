# usage: gen_names.py FN  -> C++ for "strcpy(buf + n, literal); Reg(...)" registration functions
# (agent C; fn_80168258). Uses calltrace.py for the call list and cstr.py for the literal text of each suffix label.
import re, subprocess, sys
fn = sys.argv[1]
ct = subprocess.run(['python3', 'tools/match/calltrace.py', fn], capture_output=True, text=True).stdout.splitlines()
def cstr(lbl):
    out = subprocess.run(['python3', 'tools/match/cstr.py', lbl], capture_output=True, text=True).stdout.strip()
    m = re.match(r"%s: (.*)$" % lbl, out)
    return eval(m.group(1))
cur = None
out = []
for l in ct:
    m = re.search(r'= (?:lwz|lhz|lbz)\((lbl_[0-9A-F]{8})\[', l)
    if m: cur = m.group(1); continue
    m = re.match(r'\s*\d+\s+CALL (fn_\w+)\((.*)\)((?: f\d=\w+,?)*)\s*$', l)
    if not m: continue
    f, args, rest = m.groups()
    parts = []; d = 0; c = ''
    for ch in args:
        if ch in '([': d += 1
        if ch in ')]': d -= 1
        if ch == ',' and d == 0: parts.append(c.strip()); c = ''
        else: c += ch
    if c.strip(): parts.append(c.strip())
    if f in ('fn_80190DEC', 'fn_80190E70'): continue
    slot = parts[1]
    sm = re.match(r'\(r3\? \+ (0x[0-9a-f]+)\)$', slot)
    off = int(sm.group(1), 16) if sm else 0
    fs = re.findall(r'f(\d)=(\w+)', rest)
    if f == 'fn_8011D1C4':
        fl = int(parts[3], 16)
        out.append((cur, 'Reg1(%d, %d, %s);' % (off, fl, ', '.join('%s[0]' % v for _, v in fs))))
    else:
        a = [int(x, 16) for x in parts[3:6]]
        out.append((cur, 'Reg2(%d, %d, %d, %d);' % (off, a[0], a[1], a[2])))
for lbl, call in out:
    print('    Cat("%s");' % cstr(lbl).replace('\\', '\\\\').replace('"', '\\"'))
    print('    ' + call)
