#!/usr/bin/env python3
"""usage: callseq.py DUMP FN [SELF_REGS...] -> C source for a branch-free function made of calls, stores of constants and float constant loads
(registration / description tables). The incoming integer arguments r3.. are named a0, a1, ...; every call's arguments (r3-r10, f1-f8) are
resolved symbolically (lis/addi/li/mr/lfs/fmr). Callee prototypes are inferred: pointer-like int arguments (symbol addresses, argument + offset)
are `char*`, constants `int`, floats `float`. Prints the unit to stdout; skipped registers are listed on stderr."""
import re, sys, collections
dump, fn = sys.argv[1], sys.argv[2]
nargs = int(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[3].isdigit() else 2
ARITY = {}   # callee=nint:nfloat overrides (stale registers left by an earlier call are not arguments)
for x in sys.argv[3:]:
    if '=' in x: k, v = x.split('='); ni, nf = v.split(':'); ARITY[k] = (int(ni), int(nf))
L = [l.strip() for l in open(dump) if l.strip() and not l.startswith('##')]
reg = {}
for i in range(nargs): reg['r%d' % (3 + i)] = ('arg', i)
def val(r):
    return reg.get(r)
def cstr(v):
    t = v[0]
    if t == 'arg': return 'a%d' % v[1]
    if t == 'imm': return str(v[1])
    if t == 'ha': return None
    if t == 'addr': return v[1]
    if t == 'off':
        b = cstr(v[1])
        return '(char*)%s + 0x%x' % (b, v[2]) if v[1][0] == 'arg' else '(char*)%s + 0x%x' % (b, v[2])
    if t == 'fsym': return v[1] + '[0]'
    raise ValueError(v)
calls = []; stmts = []; protos = collections.OrderedDict(); syms = {'char': set(), 'float': set()}
pend = {}   # registers (re)assigned since the last call: they are this call's arguments
calln = 0
for l in L:
    m = re.match(r'(\w+)\s*(.*)', l)
    op, rest = m.group(1), m.group(2)
    a = [x.strip() for x in rest.split(',')] if rest else []
    if op == 'lis':
        s = re.match(r'(\w+)@ha', a[1]); reg[a[0]] = ('ha', s.group(1)) if s else ('imm', int(a[1], 0) << 16); pend[a[0]] = 1
    elif op == 'addi':
        s = re.match(r'(\w+)@l', a[2])
        b = val(a[1])
        if s:
            reg[a[0]] = ('addr', s.group(1)); syms['char'].add(s.group(1))
        elif a[1] == 'r1' or a[1] == 'r0': continue
        elif b is None: raise SystemExit('addi from unknown ' + l)
        elif b[0] == 'imm': reg[a[0]] = ('imm', b[1] + int(a[2], 0))
        else:
            off = int(a[2], 0)
            if b[0] == 'off': reg[a[0]] = ('off', b[1], b[2] + off)
            else: reg[a[0]] = ('off', b, off)
        pend[a[0]] = 1
    elif op == 'li': reg[a[0]] = ('imm', int(a[1], 0)); pend[a[0]] = 1
    elif op == 'mr':
        if val(a[1]) is not None: reg[a[0]] = val(a[1]); pend[a[0]] = 1
    elif op == 'lfs':
        mm = re.match(r'(\w+)@l\((\w+)\)', a[1])
        m2 = re.match(r'0x0\((\w+)\)', a[1])
        if mm: reg[a[0]] = ('fsym', mm.group(1)); syms['float'].add(mm.group(1)); pend[a[0]] = 1
        elif m2 and val(m2.group(1)) and val(m2.group(1))[0] == 'addr':
            reg[a[0]] = ('fsym', val(m2.group(1))[1]); syms['float'].add(val(m2.group(1))[1]); pend[a[0]] = 1
        else: reg[a[0]] = None
    elif op == 'fmr': reg[a[0]] = val(a[1]); pend[a[0]] = 1
    elif op == 'stw':
        mm = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((\w+)\)', a[1])
        off, base = int(mm.group(1), 0), val(mm.group(2))
        if base is not None and mm.group(2) != 'r1':
            v = val(a[0])
            if v is None: raise SystemExit('store of unknown ' + l)
            stmts.append(('store', base, off, v))
    elif op == 'bl':
        callee = a[0]
        ints = [(r, val(r)) for r in ['r%d' % k for k in range(3, 11)] if val(r) is not None and r in pend]
        flts = [(r, val(r)) for r in ['f%d' % k for k in range(1, 9)] if val(r) is not None and r in pend]
        stmts.append(('call', callee, dict(ints), dict(flts)))
        pend = {}
        # arguments stay in registers for the next call only if still the same symbolic values (r3 = reader): keep reg map
    else:
        pass
# prototypes: the integer args used by a callee = union of registers seen; give each a type
info = collections.defaultdict(lambda: {'i': {}, 'f': set()})
for s in stmts:
    if s[0] != 'call': continue
    c = info[s[1]]
    for r, v in s[2].items():
        k = int(r[1:]) - 3
        c['i'].setdefault(k, set()).add('imm' if v[0] == 'imm' else 'ptr')
    for r in s[3]: c['f'].add(int(r[1:]) - 1)
# the registers that persist across calls (r3 = reader) are not in `pend` after the first call: add them for every call
for s in stmts:
    if s[0] != 'call': continue
    c = info[s[1]]
    nmax = max(c['i']) if c['i'] else -1
    for k in range(nmax + 1):
        if 'r%d' % (3 + k) not in s[2] and val('r%d' % (3 + k)) is not None: pass
out = ['#include "port/types.h"', '#define F(T, p, off) PORT_F(T, p, off)', 'extern "C" {']
for name, c in info.items():
    n = max(c['i']) + 1 if c['i'] else 0
    if name in ARITY: n = ARITY[name][0]
    ps = []
    for k in range(n):
        ty = c['i'].get(k, {'ptr'})
        ps.append('int' if ty == {'imm'} else 'char*')
    nf = max(c['f']) + 1 if c['f'] else 0
    if name in ARITY: nf = ARITY[name][1]
    ps += ['float'] * nf
    out.append('void %s(%s);' % (name, ', '.join(ps) or 'void'))
for s in sorted(syms['char'] - syms['float']): out.append('extern char %s[];' % s)
for s in sorted(syms['float']): out.append('extern float %s[];' % s)
out.append('}')
out.append('extern "C" void %s(%s) {' % (fn, ', '.join('char* a%d' % i for i in range(nargs))))
# re-run the simulation to emit statements with the registers as they were at each call
reg = {}
for i in range(nargs): reg['r%d' % (3 + i)] = ('arg', i)
pend = {}
for l in L:
    m = re.match(r'(\w+)\s*(.*)', l); op, rest = m.group(1), m.group(2)
    a = [x.strip() for x in rest.split(',')] if rest else []
    if op == 'lis':
        s = re.match(r'(\w+)@ha', a[1]); reg[a[0]] = ('ha', s.group(1)) if s else ('imm', int(a[1], 0) << 16)
    elif op == 'addi':
        s = re.match(r'(\w+)@l', a[2]); b = reg.get(a[1])
        if s: reg[a[0]] = ('addr', s.group(1))
        elif a[1] in ('r1',): pass
        elif b[0] == 'imm': reg[a[0]] = ('imm', b[1] + int(a[2], 0))
        elif b[0] == 'off': reg[a[0]] = ('off', b[1], b[2] + int(a[2], 0))
        else: reg[a[0]] = ('off', b, int(a[2], 0))
    elif op == 'li': reg[a[0]] = ('imm', int(a[1], 0))
    elif op == 'mr': reg[a[0]] = reg.get(a[1])
    elif op == 'lfs':
        mm = re.match(r'(\w+)@l\((\w+)\)', a[1])
        m2 = re.match(r'0x0\((\w+)\)', a[1])
        reg[a[0]] = ('fsym', mm.group(1)) if mm else (('fsym', reg[m2.group(1)][1]) if m2 and reg.get(m2.group(1)) and reg[m2.group(1)][0] == 'addr' else None)
    elif op == 'fmr': reg[a[0]] = reg.get(a[1])
    elif op == 'stw':
        mm = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((\w+)\)', a[1])
        if mm.group(2) != 'r1' and reg.get(mm.group(2)) is not None:
            b = reg[mm.group(2)]; off = int(mm.group(1), 0); v = reg[a[0]]
            base = cstr(b) if b[0] != 'arg' else 'a%d' % b[1]
            out.append('    F(%s, %s, 0x%x) = %s;' % ('char*' if v[0] in ('off', 'addr') else 'int', base, off, ('(char*)%s' % cstr(v)) if v[0] == 'off' else cstr(v)))
    elif op == 'bl':
        c = info[a[0]]
        n = max(c['i']) + 1 if c['i'] else 0
        if a[0] in ARITY: n = ARITY[a[0]][0]
        args = []
        for k in range(n):
            v = reg.get('r%d' % (3 + k))
            s_ = (cstr(v) if v else None) or '0'
            args.append(('(char*)%s' % s_) if v and v[0] == 'off' else s_)
        nf = max(c['f']) + 1 if c['f'] else 0
        if a[0] in ARITY: nf = ARITY[a[0]][1]
        for k in range(nf):
            v = reg.get('f%d' % (1 + k)); args.append((cstr(v) if v else None) or '0.0f')
        out.append('    %s(%s);' % (a[0], ', '.join(args)))
out.append('}')
print('\n'.join(out))
