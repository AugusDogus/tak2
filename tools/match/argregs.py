# argregs.py ADDR...: argument registers (r3-r10, f1-f8) each function reads before writing them,
# scanning linearly (across branches) until the first call; registers saved to the stack in the
# prologue count. An estimate: check the callers when it matters.
import sys, re, subprocess
for a in sys.argv[1:]:
    out = subprocess.run(['python3', 'tools/match/fn.py', a], capture_output=True, text=True).stdout
    written, used = set(), []
    for l in out.split('\n'):
        l = re.sub(r'^/\* [0-9A-F ]+ \*/\t', '', l).strip()
        if not l or l.startswith('#') or l.startswith('.L'): continue
        m = re.match(r'(\S+)\s*(.*)', l); op, rest = m.group(1), m.group(2)
        ops = [x.strip() for x in rest.split(',')]
        regs = re.findall(r'\b([rf]\d+)\b', rest)
        if op in ('bl', 'blrl', 'bctrl'): break
        if op.startswith('b'): continue
        if op.startswith('st') and not op.startswith('stw') is False: pass
        srcs = regs[1:] if not op.startswith('st') and not op.startswith('cmp') and not op.startswith('fcmp') and op not in ('mtlr', 'mtctr') else regs
        if op.startswith('stm'): srcs = []
        for r in srcs:
            if r not in written and r not in used and re.fullmatch(r'r([3-9]|10)|f[1-8]', r): used.append(r)
        if regs and not op.startswith('st') and not op.startswith('cmp') and not op.startswith('fcmp') and op not in ('mtlr', 'mtctr'):
            written.add(regs[0])
    print(a, sorted(used, key=lambda r: (r[0], int(r[1:]))))
