#!/usr/bin/env python3
"""symgen.py ASM ARGMAP [start end]: symbolic execution of straight-line PPC float code (fn.py dump, prefix stripped)
and C++ emission. ARGMAP e.g. 'r3=o,r4=a'. Prints C++ statements (floats as temps; stores to non-stack memory as
F(float, base, off) = ...; fcmpu+branch as `if (a < b) goto fail;`). Fused ops are emitted as `a*b + c` with a plain
product addend held in a volatile (keeps the original's rounding order). Needs review by hand: loops, calls and
integer logic are only listed."""
import sys, re
asm = [l.rstrip() for l in open(sys.argv[1]) if l.strip() and not l.startswith('##')]
argmap = dict(kv.split('=') for kv in sys.argv[2].split(',')) if len(sys.argv) > 2 and sys.argv[2] else {}
s0 = int(sys.argv[3]) if len(sys.argv) > 3 else 0
s1 = int(sys.argv[4]) if len(sys.argv) > 4 else len(asm)
R = {}; Fr = {}; M = {}   # int regs: ('sp',off)|('base',expr,off)|('int',val)|('val',expr) ; float regs: expr tuples ; memory (stack only)
for r, n in argmap.items(): R[r] = ('sp', int(n[3:], 0)) if n.startswith('sp+') else ('base', n, 0)
R['r1'] = ('sp', 0)
import os
for kv in filter(None, os.environ.get('SYM_PRE', '').split(',')):
    k, v = kv.split('='); M[('sp', int(k[3:], 0))] = ('in', v)
cmp_ = [None]
out = []
tmpn = [0]; cse = {}; pv = {}; lv = {}
def tmp(): tmpn[0] += 1; return 't%d' % tmpn[0]
def ireg(r):
    if r not in R: R[r] = ('base', 'in_' + r, 0)
    return R[r]
def fexpr(r): return Fr.get(r, ('in', r))
def istr(v):
    if v[0] == 'base': return v[1] if v[2] == 0 else '((char*)%s + 0x%x)' % (v[1], v[2])
    if v[0] == 'word': return pvar(v[1])
    if v[0] == 'int': return str(v[1])
    if v[0] == 'sp': return 'sp+0x%x' % v[1]
    return str(v)
def basestr(b):
    return b[1] if b[2] == 0 else '(char*)%s + 0x%x' % (b[1], b[2])
def pvar(a):
    k = (a[1], a[2])
    if k not in pv:
        pv[k] = 'p%d' % (len(pv) + 1)
        out.append('char* %s = F(char*, %s, 0x%x);' % (pv[k], a[1], a[2]))
    return pv[k]
def lvar(a):
    k = (a[1], a[2])
    if k not in lv:
        lv[k] = 'v%d' % (len(lv) + 1)
        out.append('float %s = F(float, %s, 0x%x);' % (lv[k], a[1], a[2]))
    return lv[k]
def addr(spec):
    m = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', spec); off = int(m.group(1), 0); b = ireg(m.group(2))
    if b[0] == 'word':
        b = ('base', pvar(b[1]), 0); R[m.group(2)] = b
    if b[0] == 'sp': return ('sp', b[1] + off)
    if b[0] == 'base': return ('mem', b[1], b[2] + off)
    if b[0] == 'val': return ('mem', 'F(char*, %s)' % b[1], off)
    return ('mem', '?', off)
def ptrname(a): return 'F(char*, %s, 0x%x)' % (a[1], a[2])
def render(e, top=True):
    """Emit temps for an expression tree; returns a C++ expression/identifier."""
    if e in cse: return cse[e]
    k = e[0]
    if k == 'ld':
        v = 'F(float, %s, 0x%x)' % (e[1], e[2])
        return v
    if k == 'g': return '%s[0]' % e[1]
    if k == 'in': return e[1]
    if k == 'neg': return '(-%s)' % render(e[1])
    if k == 'abs': return '__builtin_fabsf(%s)' % render(e[1])
    if k in ('mul', 'add', 'sub', 'div'):
        a, b = render(e[1]), render(e[2]); op = {'mul': '*', 'add': '+', 'sub': '-', 'div': '/'}[k]
        v = tmp(); out.append('float %s = %s %s %s;' % (v, a, op, b)); cse[e] = v; return v
    if k in ('fma', 'fms'):
        c = e[3]; cr = render(c)
        if c[0] == 'mul' and cse.get(c, '').startswith('t'):
            v0 = cse[c]
            for ix in range(len(out) - 1, -1, -1):
                if out[ix].startswith('float %s =' % v0):
                    out[ix] = 'volatile ' + out[ix]
                    break
        a, b = render(e[1]), render(e[2]); v = tmp()
        out.append('float %s = %s * %s %s %s;' % (v, a, b, '+' if k == 'fma' else '-', cr)); cse[e] = v; return v
    raise Exception(e)
for idx in range(s0, min(s1, len(asm))):
    l = re.sub(r'^/\*.*\*/\s*', '', asm[idx]).strip()
    if l.startswith('.L'): out.append('// ' + l); continue
    p = l.split(None, 1); op = p[0]; args = [a.strip() for a in re.findall(r'[^,]+\([^)]*\)|[^,]+', p[1])] if len(p) > 1 else []
    if op == 'mr': R[args[0]] = ireg(args[1])
    elif op == 'slwi': R[args[0]] = ('int', '(%s << %s)' % (istr(ireg(args[1])), args[2]))
    elif op == 'mulli': R[args[0]] = ('int', '(%s * %s)' % (istr(ireg(args[1])), args[2]))
    elif op == 'add':
        a1, a2 = ireg(args[1]), ireg(args[2])
        if a1[0] in ('base', 'word') or a2[0] in ('base', 'word'):
            if a1[0] not in ('base', 'word'): a1, a2 = a2, a1
            nm_ = 'q%d' % (tmpn[0]); tmpn[0] += 1
            out.append('char* %s = (char*)%s + %s;' % (nm_, istr(a1), istr(a2)))
            R[args[0]] = ('base', nm_, 0)
        else: R[args[0]] = ('int', '(%s + %s)' % (istr(a1), istr(a2)))
    elif op == 'lhzx':
        a1, a2 = ireg(args[1]), ireg(args[2])
        nm_ = 'i%d' % (tmpn[0]); tmpn[0] += 1
        b_, x_ = (a2, a1) if a2[0] in ('base','word') else (a1, a2)
        out.append('int %s = F(unsigned short, %s, %s);' % (nm_, istr(b_), istr(x_)))
        R[args[0]] = ('int', nm_)
    elif op == 'li': R[args[0]] = ('int', int(args[1], 0))
    elif op == 'lis': R[args[0]] = ('int', args[1])
    elif op == 'addi':
        b = ireg(args[1])
        if b[0] == 'word': b = ('base', pvar(b[1]), 0)
        if b[0] == 'sp': R[args[0]] = ('sp', b[1] + int(args[2], 0))
        elif b[0] == 'base': R[args[0]] = ('base', b[1], b[2] + int(args[2], 0))
        else: R[args[0]] = ('int', args[2])
    elif op == 'lwzx':
        R[args[0]] = ('base', 'n', 0); out.append('// lwzx -> n (node pointer)')
    elif op in ('lwz', 'lbz', 'lhz'):
        m = re.match(r'(\S+)@l\((r\d+)\)', args[1]) or re.match(r'(\S+)@sda21\((r\d+)\)', args[1])
        if m: R[args[0]] = ('int', m.group(1)); continue
        a = addr(args[1])
        if a[0] == 'sp': R[args[0]] = M.get(a, ('val', 'stk%x' % a[1]))
        else: R[args[0]] = ('word', a) if op == 'lwz' else ('int', 'F(unsigned %s, %s, 0x%x)' % ('short' if op == 'lhz' else 'char', a[1], a[2]))
    elif op == 'stw':
        a = addr(args[1]); v = ireg(args[0])
        if a[0] == 'sp': M[a] = ('in', lvar(v[1])) if v[0] == 'word' else v
        else: out.append('F(int, %s, 0x%x) = %s;' % (a[1], a[2], ('F(int, %s, 0x%x)' % (v[1][1], v[1][2])) if v[0] == 'word' else (v[1] if v[0] in ('val', 'int') else '/*ptr*/0')))
    elif op == 'lfsx':
        a1, a2 = ireg(args[1]), ireg(args[2])
        b_, x_ = (a2, a1) if a2[0] in ('base', 'word') else (a1, a2)
        lv_ = 'x%d' % tmpn[0]; tmpn[0] += 1
        out.append('float %s = F(float, %s, %s);' % (lv_, istr(b_), istr(x_)))
        Fr[args[0]] = ('in', lv_)
    elif op in ('lfs',):
        m = re.match(r'(\S+)@l\((r\d+)\)', args[1])
        if m: Fr[args[0]] = ('g', m.group(1)); continue
        m2 = re.match(r'(\S+)@sda21', args[1])
        if m2: Fr[args[0]] = ('g', m2.group(1)); continue
        a = addr(args[1])
        Fr[args[0]] = M[a] if a[0] == 'sp' and a in M else (('in', 'stk%x' % a[1]) if a[0] == 'sp' else ('in', lvar(a)))
    elif op == 'stfs':
        a = addr(args[1]); v = fexpr(args[0])
        if a[0] == 'sp': M[a] = v
        else: out.append('F(float, %s, 0x%x) = %s;' % (a[1], a[2], render(v)))
    elif op == 'fmr': Fr[args[0]] = fexpr(args[1])
    elif op == 'fneg': Fr[args[0]] = ('neg', fexpr(args[1]))
    elif op == 'fabs': Fr[args[0]] = ('abs', fexpr(args[1]))
    elif op == 'fmuls': Fr[args[0]] = ('mul', fexpr(args[1]), fexpr(args[2]))
    elif op == 'fadds': Fr[args[0]] = ('add', fexpr(args[1]), fexpr(args[2]))
    elif op == 'fsubs': Fr[args[0]] = ('sub', fexpr(args[1]), fexpr(args[2]))
    elif op == 'fdivs': Fr[args[0]] = ('div', fexpr(args[1]), fexpr(args[2]))
    elif op == 'fmadds': Fr[args[0]] = ('fma', fexpr(args[1]), fexpr(args[2]), fexpr(args[3]))
    elif op == 'fmsubs': Fr[args[0]] = ('fms', fexpr(args[1]), fexpr(args[2]), fexpr(args[3]))
    elif op == 'fcmpu': cmp_[0] = (fexpr(args[-2]), fexpr(args[-1]))
    elif op in ('blt', 'bgt', 'bge', 'ble', 'beq', 'bne') and cmp_[0]:
        a, b = cmp_[0]; sym = {'blt': '<', 'bgt': '>', 'bge': '>=', 'ble': '<=', 'beq': '==', 'bne': '!='}[op]
        out.append('if (%s %s %s) goto %s;' % (render(a), sym, render(b), args[-1].lstrip('.')))
    elif op == 'bl':
        out.append('// CALL %s r3=%s r4=%s r5=%s' % (args[0], R.get('r3'), R.get('r4'), R.get('r5')))
        for rn in ('r3', 'r4', 'r5', 'r6'):
            rv = R.get(rn)
            if rv and rv[0] == 'sp':
                ws = []
                for k in range(16):
                    key = ('sp', rv[1] + 4 * k)
                    if key in M and M[key][0] != 'base':
                        ws.append((k, M[key]))
                for k, e in ws:
                    out.append('// %s[%d] = %s' % (rn + '@sp+%#x' % rv[1], k, render(e)))
        for rn in ('r3', 'r4', 'r5', 'r6', 'r7', 'r8', 'r9', 'r10', 'r0', 'r11', 'r12'): R.pop(rn, None)
        fnm = {'fn_8018D424': 'fn_8018D424', 'fn_8018D25C': 'fn_8018D25C', 'fn_8018CF54': 'fn_8018CF54'}.get(args[0])
        if fnm:
            a1 = render(fexpr('f1')); tmpn[0] += 1; v = 'c%d' % tmpn[0]
            out.append('float %s = %s(%s);' % (v, fnm, a1))
            for k in range(0, 14): Fr.pop('f%d' % k, None)
            Fr['f1'] = ('in', v)
        else:
            for k in range(0, 14): Fr.pop('f%d' % k, None)
    elif op in ('stwu', 'mflr', 'stmw', 'stfd', 'lmw', 'lfd', 'blr', 'mtlr', 'mtcrf', 'mfcr', 'li'): pass
    else: out.append('// ?? ' + l)
print('\n'.join(out))
