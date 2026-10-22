# initseq.py FN PPC_ARGS [FN_ARGS]: generate the body of a static-initialiser-style function from
# the original's ordered writes and calls (ppcdiff PPCWRITES=seq). Calls are emitted with their
# argument registers (addresses become symbols), results of calls are kept in locals and writes of
# those results (or result + offset) use them; every other write becomes a constant store
# `F(T, sym, off) = value;` in original order. The output needs a human pass for readability
# (names, loops), but is exact for the path that was run.
import sys, os, re, subprocess
fn, args = sys.argv[1], sys.argv[2]
nargs = int(sys.argv[3]) if len(sys.argv) > 3 else 4
R = os.getcwd()
dummy = R + '/build/match/initseq_dummy.cpp'
open(dummy, 'w').write('extern "C" void %s(int a, int b) {}\n' % fn)
env = dict(os.environ, PPCWRITES='seq', PPC_ARGS=args)
out = subprocess.run(['python3', 'tools/match/ppcdiff.py', fn, dummy, '--trials', '1'], capture_output=True, text=True, env=env).stdout
syms = []
for l in open('config/G2FE78/symbols.txt'):
    m = re.match(r'(\S+) = \.(\w+):0x([0-9A-F]+);.*?size:0x([0-9A-F]+)', l)
    if m: syms.append((int(m.group(3), 16), int(m.group(4), 16), m.group(1), m.group(2)))
def sym_of(a):
    for s, n, name, sec in syms:
        if s <= a < s + n: return name, a - s, sec
    return None, 0, None
used, lines, results = [], [], []
pending = None
for l in out.split('\n'):
    f = l.split()
    if not f or f[0] not in ('C', 'W', 'R'): continue
    if f[0] == 'C':
        name = f[1]; regs = [int(x, 16) for x in f[2:2 + nargs]]
        pending = (name, regs)
    elif f[0] == 'R':
        name, regs = pending
        a = []
        for v in regs:
            s_, o_, sec = sym_of(v)
            if s_ and v >= 0x80000000:
                if s_ not in used: used.append(s_)
                a.append(s_ + ('' if o_ == 0 else ' + 0x%x' % o_))
            else: a.append(hex(v))
        var = 'r%d' % len(results)
        results.append((int(f[1], 16), var))
        lines.append('    char* %s = (char*)%s(%s);' % (var, name, ', '.join(a)))
    else:
        a, n, v = int(f[1], 16), int(f[2]), int(f[3], 16)
        s_, o_, sec = sym_of(a)
        if not s_: lines.append('    // write to unmapped %08x' % a); continue
        if s_ not in used: used.append(s_)
        val = hex(v)
        for rv, var in results:
            if v == rv and n == 4 and rv > 0x10: val = '(int)' + var
        t = {4: 'int', 2: 'short', 1: 'char'}[n]
        lines.append('    F(%s, %s, 0x%x) = %s;' % (t, s_, o_, val))
print('\n'.join('extern "C" char %s[];' % s for s in used))
print('\n'.join(lines))
